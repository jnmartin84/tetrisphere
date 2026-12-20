# Adapted from the Wave Race 64 decomp Makefile (mkst/sssv lineage)
BASENAME  = tetrisphere
VERSION  := us

NO_COL  := \033[0m
GREEN   := \033[0;32m
PINK    := \033[0;35m
CYAN    := \033[0;36m

BUILD_DIR = build
TOOLS_DIR = tools
HOST_CC ?= gcc

ASM_DIRS   := $(shell find asm -type d -not -path "asm/nonmatchings*" 2>/dev/null)
SRC_DIRS   := $(shell find src -type d 2>/dev/null)
ASSET_DIRS := $(shell find assets -type d 2>/dev/null)

S_FILES   = $(foreach dir,$(ASM_DIRS),$(wildcard $(dir)/*.s))
C_FILES   = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
BIN_FILES = assets/ipl3.bin assets/CD3F0.bin

O_FILES := $(foreach file,$(S_FILES),$(BUILD_DIR)/$(file:.s=.o)) \
           $(foreach file,$(C_FILES),$(BUILD_DIR)/$(file:.c=.o)) \
           $(foreach file,$(BIN_FILES),$(BUILD_DIR)/$(file:.bin=.o))

CROSS   := mips-linux-gnu-
AS       = $(CROSS)as
LD       = $(CROSS)ld
OBJCOPY  = $(CROSS)objcopy
PYTHON   = python3

# Pinned upstream IDO 5.3; setup downloads only when the host cache is missing or invalid.
IDO_CC := $(shell $(PYTHON) tools/setup_ido.py --cc-path)
CC = $(IDO_CC)

# Bare `make` must build and verify the full ROM, not the first rule in the file
# (the libc/ll.o rule below).
.DEFAULT_GOAL := default

OPT_FLAGS = -O1
GFLAG = -g

# game2 (ROM 0x5D240+) is a separate original TU: IDO 5.3 -O2 -g0 -mips1
# code_4D170 (main-segment game code) is -O2 -g0 -mips1 like game2, not the -O1 -g default.
$(BUILD_DIR)/src/code_8170.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/code_8170.o: GFLAG := -g0
$(BUILD_DIR)/src/code_4D170.o: OPT_FLAGS := -O2 -Wo,-loopunroll,1
$(BUILD_DIR)/src/code_4D170.o: GFLAG := -g0
# code_54150 (func_80078DA0, ROM 0x54150) is its own TU: plain -O2 with loop unrolling ON.
# code_4D170 carries -loopunroll,1 only for func_800750C8; this function needs the default.
$(BUILD_DIR)/src/code_54150.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/code_54150.o: GFLAG := -g0
$(BUILD_DIR)/src/game2.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/game2.o: GFLAG := -g0
# audiomgr.c (ROM 0x59BB0, SDK-demo audiomgr.c layer) is IDO 5.3 -O2 -g0 like game2
$(BUILD_DIR)/src/audiomgr.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/audiomgr.o: GFLAG := -g0
$(BUILD_DIR)/src/audio_engine.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/audio_engine.o: GFLAG := -g0
# game2 .rodata must land 4-aligned at 0xCC214 (retail link packed it at vaddr ...E64); GNU ld honors the section alignment attr, so drop it from 16 to 4
$(BUILD_DIR)/src/game2.o: RODATA_ALIGN4 := 1

### Per-file flag overrides
MIPSISET  = -mips1 -32

INCLUDE_CFLAGS = -I . -I include -I include/libc

### libultra 2.0H (tools/ultralib source): -O1 -mips2 -g0
$(BUILD_DIR)/src/libultra/%.o: GFLAG := -g0
$(BUILD_DIR)/src/libultra/%.o: MIPSISET := -mips2 -32
$(BUILD_DIR)/src/libultra/%.o: INCLUDE_CFLAGS := -I $(TOOLS_DIR)/ultralib/include -I $(TOOLS_DIR)/ultralib/include/PR
$(BUILD_DIR)/src/libultra/%.o: DEFINES := -D_LANGUAGE_C -D_FINALROM -DNDEBUG -DBUILD_VERSION=VERSION_H
# gu math files were compiled -O2
$(BUILD_DIR)/src/libultra/gu/%.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/libultra/gu/%.o: INCLUDE_CFLAGS := -I $(TOOLS_DIR)/ultralib/include -I $(TOOLS_DIR)/ultralib/include/PR -I $(TOOLS_DIR)/ultralib/src/gu
# ...except these, which were compiled -O3
$(BUILD_DIR)/src/libultra/gu/translate.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/libultra/gu/mtxcatf.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/libultra/gu/lookat.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/libultra/gu/rotaterpy.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/libultra/gu/scale.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/libultra/gu/ortho.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/libultra/gu/rotate.o: OPT_FLAGS := -O3
# ...and these three only match under IDO 5.3 (lib mixes compiler versions)
$(BUILD_DIR)/src/libultra/gu/sinf.o: CC = $(IDO_CC)
$(BUILD_DIR)/src/libultra/gu/sins.o: CC = $(IDO_CC)
$(BUILD_DIR)/src/libultra/gu/coss.o: CC = $(IDO_CC)
# libc files need stdlib.h/stdarg.h/string.h, absent from ultralib's include tree
$(BUILD_DIR)/src/libultra/libc/%.o: INCLUDE_CFLAGS := -I $(TOOLS_DIR)/ultralib/include -I $(TOOLS_DIR)/ultralib/include/PR -I include/libc -I $(TOOLS_DIR)/ultralib/src/libc
# audio (classic libaudio) files were compiled -O2; a few only match under IDO 5.3
$(BUILD_DIR)/src/libultra/audio/%.o: OPT_FLAGS := -O2
$(BUILD_DIR)/src/libultra/audio/%.o: INCLUDE_CFLAGS := -I $(TOOLS_DIR)/ultralib/include -I $(TOOLS_DIR)/ultralib/include/PR -I $(TOOLS_DIR)/ultralib/src/audio -I include/libc
$(BUILD_DIR)/src/libultra/audio/synstartvoiceparam.o: CC = $(IDO_CC)
$(BUILD_DIR)/src/libultra/audio/heapalloc.o: CC = $(IDO_CC)
# n_audio = the game's early libaudio copy: IDO 5.3 -O3 -mips2 -g0. IDO -O3 emits an 8-byte
# out-of-line dead copy (jr ra; nop) of a fully-inlined static as LEADING .text; that stub is
# real ROM content. synthesizer.o's leading stub lives at 0xAB950 (its .text start), with
# _timeToSamples at 0xAB958.
$(BUILD_DIR)/src/n_audio/%.o: CC = $(IDO_CC)
$(BUILD_DIR)/src/n_audio/%.o: OPT_FLAGS := -O3
$(BUILD_DIR)/src/n_audio/%.o: GFLAG := -g0
$(BUILD_DIR)/src/n_audio/%.o: MIPSISET := -mips2 -32
$(BUILD_DIR)/src/n_audio/%.o: INCLUDE_CFLAGS := -I $(TOOLS_DIR)/ultralib/include -I $(TOOLS_DIR)/ultralib/include/PR -I $(TOOLS_DIR)/ultralib/src/audio -I include/libc
$(BUILD_DIR)/src/n_audio/%.o: DEFINES := -D_LANGUAGE_C -D_FINALROM -DNDEBUG -DBUILD_VERSION=VERSION_H
# n_audio/env = libaudio env.c (the ROM's "drvrnew" segment @0x2160). Built MIPS I with
# asserts ACTIVE (load-delay nops + assert() bounds-checks are visible in the ROM), unlike
# the -mips2 -g0 -DNDEBUG synthesizer/sl.
$(BUILD_DIR)/src/n_audio/env.o: OPT_FLAGS := -O1
$(BUILD_DIR)/src/n_audio/env.o: GFLAG := -g
$(BUILD_DIR)/src/n_audio/env.o: MIPSISET := -mips1 -32
$(BUILD_DIR)/src/n_audio/env.o: DEFINES := -D_LANGUAGE_C -D_FINALROM -DBUILD_VERSION=VERSION_H
AUDIO_53_O3 := drvrnew synallocfx synallocvoice mainbus resample auxbus save load reverb
$(foreach f,$(AUDIO_53_O3),$(eval $(BUILD_DIR)/src/libultra/audio/$(f).o: CC = $(IDO_CC)))
$(foreach f,$(AUDIO_53_O3),$(eval $(BUILD_DIR)/src/libultra/audio/$(f).o: OPT_FLAGS := -O3))

# these io files only match under IDO 5.3 (still -O1)
$(BUILD_DIR)/src/libultra/io/aisetfreq.o: CC = $(IDO_CC)
$(BUILD_DIR)/src/libultra/os/initialize.o: CC = $(IDO_CC)
$(BUILD_DIR)/src/libultra/io/devmgr.o: CC = $(IDO_CC)

# the libc core (printf machinery, ldiv) only matches under IDO 5.3 -O3
LIBC_53_O3 := xprintf xlitob xldtob ldiv string sprintf
$(foreach f,$(LIBC_53_O3),$(eval $(BUILD_DIR)/src/libultra/libc/$(f).o: CC = $(IDO_CC)))
$(foreach f,$(LIBC_53_O3),$(eval $(BUILD_DIR)/src/libultra/libc/$(f).o: OPT_FLAGS := -O3))
# sptask.c: retail lib built with the GBI microcode define (OS_YIELD_DATA_SIZE 0xC00)
$(BUILD_DIR)/src/libultra/io/sptask.o: DEFINES := -D_LANGUAGE_C -D_FINALROM -DNDEBUG -DBUILD_VERSION=VERSION_H -DF3DEX_GBI
# ll.c was compiled -mips3 in the retail lib (64-bit ld/dmultu in ROM).
# GNU ld refuses ARCH_3 objects in a 32-bit link, so patch e_flags to ARCH_2
# after compiling; the encoded instructions are untouched.
$(BUILD_DIR)/src/libultra/libc/ll.o: MIPSISET := -mips3 -32
$(BUILD_DIR)/src/libultra/libc/ll.o: src/libultra/libc/ll.c
	@mkdir -p $(dir $@)
	@$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(MIPSISET) -o $@ $<
	@$(PYTHON) -c "import struct;p='$@';d=bytearray(open(p,'rb').read());d[0x24:0x28]=struct.pack('>I',(struct.unpack('>I',d[0x24:0x28])[0]&0x0FFFFFFF)|0x10000000);open(p,'wb').write(d)"
	@printf "[ IDO -mips3, e_flags patched to mips2 ]  $<\n"

ASFLAGS      = -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include
OBJCOPYFLAGS = -O binary

DEFINES := -D_LANGUAGE_C -D_FINALROM -DTARGET_N64

CFLAGS = -Wab,-r4300_mul -non_shared -G 0 -Xcpluscomm -fullwarn -nostdinc $(GFLAG)
CFLAGS += $(DEFINES)
CFLAGS += -woff 624,649,838,712,516,513,596,564,594,709,807
CFLAGS += $(INCLUDE_CFLAGS)
CFLAGS += $(EXTRA_CFLAGS)

TARGET    = $(BUILD_DIR)/$(BASENAME).$(VERSION)
LD_SCRIPT = $(BASENAME).ld

LD_FLAGS  = -T $(LD_SCRIPT) -T hardware_regs.ld -T undefined_syms.txt -T undefined_funcs_auto.txt -T undefined_syms_auto.txt
LD_FLAGS += -Map $(TARGET).map --no-check-sections

### Targets

default: verify

verify: $(TARGET).z64
	@$(PYTHON) tools/rom.py verify

setup-ido:
	@$(PYTHON) tools/setup_ido.py

tools: setup-ido $(BUILD_DIR)/tools/n64crc

$(foreach file,$(C_FILES),$(BUILD_DIR)/$(file:.c=.o)): | tools

assets: tools/rom.py
	@$(PYTHON) tools/rom.py extract

$(BIN_FILES): | assets

dirs:
	$(foreach dir,$(ASM_DIRS) $(SRC_DIRS) $(ASSET_DIRS),$(shell mkdir -p $(BUILD_DIR)/$(dir)))

extract: assets

clean:
	rm -rf build

distclean: clean
	rm -f $(BIN_FILES)

### Recipes

$(TARGET).elf: dirs $(LD_SCRIPT) $(O_FILES)
	@rm -f $(TARGET).z64 $(TARGET).bin $@
	@$(LD) $(LD_FLAGS) -o $@
	@printf "[$(PINK) GNU Linker $(NO_COL)]  $@\n"

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(MIPSISET) -o $@ $<
	$(if $(RODATA_ALIGN4),@$(OBJCOPY) --set-section-alignment .rodata=4 $@)
	@printf "[$(GREEN) IDO 5.3 $(NO_COL)]  $<\n"

# the two data blobs flanking the game2 .rodata carve (0xCC214, 4-aligned) must keep
# exact (unpadded) sizes and 4-align so the carve tiles
CARVE_NEIGHBORS := $(BUILD_DIR)/asm/data/C6370.data.o $(BUILD_DIR)/asm/data/C7340.data.o $(BUILD_DIR)/asm/data/C9230.data.o $(BUILD_DIR)/asm/data/CC244.data.o $(BUILD_DIR)/asm/data/CC3A4.data.o $(BUILD_DIR)/asm/data/CC3A8.data.o $(BUILD_DIR)/asm/data/C9AFC.data.o $(BUILD_DIR)/asm/data/B8880.data.o $(BUILD_DIR)/asm/data/BAAB0.data.o $(BUILD_DIR)/asm/data/C9450.data.o
$(CARVE_NEIGHBORS): ASFLAGS += -no-pad-sections

# These raw BSS fragments meet C storage at eight-byte-offset boundaries.
# Preserve their exact lengths instead of rounding their tails to 16 bytes.
$(BUILD_DIR)/asm/data/game_bss_before_boot_runtime.bss.o $(BUILD_DIR)/asm/data/game_bss_before_boot_threads.bss.o $(BUILD_DIR)/asm/data/game_bss_before_pi.bss.o $(BUILD_DIR)/asm/data/game_bss_before_scheduler_stack.bss.o $(BUILD_DIR)/asm/data/game_bss_before_fault_text_cursor.bss.o $(BUILD_DIR)/asm/data/game_bss_before_frontend_format.bss.o $(BUILD_DIR)/asm/data/game_bss_before_frontend_menu.bss.o $(BUILD_DIR)/asm/data/game_bss_before_saved_players.bss.o $(BUILD_DIR)/asm/data/game_bss_before_menu_saved.bss.o $(BUILD_DIR)/asm/data/game_bss_before_menu_transforms.bss.o $(BUILD_DIR)/asm/data/game_bss_before_menu_rotation.bss.o $(BUILD_DIR)/asm/data/game_bss_before_menu_matrix.bss.o $(BUILD_DIR)/asm/data/game_bss_before_menu_motion.bss.o $(BUILD_DIR)/asm/data/game_bss_before_result_values.bss.o $(BUILD_DIR)/asm/data/game_bss_before_frontend_meshes.bss.o $(BUILD_DIR)/asm/data/game_bss_before_hud_state.bss.o $(BUILD_DIR)/asm/data/game_bss_before_animation_objects.bss.o $(BUILD_DIR)/asm/data/game_bss_before_menu_history.bss.o $(BUILD_DIR)/asm/data/game_bss_before_graphics_task_buffers.bss.o $(BUILD_DIR)/asm/data/game_bss_before_audio_gain.bss.o $(BUILD_DIR)/asm/data/game_bss_between_audio_queues.bss.o $(BUILD_DIR)/asm/data/game_bss_before_audio_commands.bss.o $(BUILD_DIR)/asm/data/game_bss_before_audio_events.bss.o $(BUILD_DIR)/asm/data/game_bss_before_audio_limits.bss.o $(BUILD_DIR)/asm/data/game_bss_before_audio_dma.bss.o $(BUILD_DIR)/asm/data/game_bss_before_animation_audio_contexts.bss.o $(BUILD_DIR)/asm/data/game_bss_before_audio_voices.bss.o $(BUILD_DIR)/asm/data/game_bss_before_lw_filter.bss.o $(BUILD_DIR)/asm/data/game_bss_before_lw_cursors.bss.o $(BUILD_DIR)/asm/data/game_bss_before_primary_mask.bss.o $(BUILD_DIR)/asm/data/game_bss.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_piece_lookup.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_secondary_mask.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_board_aux.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_palettes.bss.o $(BUILD_DIR)/asm/data/game_bss_before_secondary_grid.bss.o $(BUILD_DIR)/asm/data/game_bss_before_geometry_input.bss.o $(BUILD_DIR)/asm/data/game_bss_before_collision_geometry.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_display_indices.bss.o $(BUILD_DIR)/asm/data/game_bss_before_fading_sprites.bss.o $(BUILD_DIR)/asm/data/game_bss_before_effect_camera.bss.o $(BUILD_DIR)/asm/data/game_bss_before_versus_slots.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_versus.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_board.bss.o $(BUILD_DIR)/asm/data/game_bss_b_before_occupancy.bss.o $(BUILD_DIR)/asm/data/game_bss_b.bss.o: ASFLAGS += -no-pad-sections

# n_audio/sl (asm tail of sl.c before the synthesizer C object) must keep its exact
# 0xC8 .text size (no 16-byte pad) so synthesizer.o tiles at 0xAB958
SL_NOPAD := $(BUILD_DIR)/asm/n_audio/sl.o
$(SL_NOPAD): ASFLAGS += -no-pad-sections

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	@$(AS) $(ASFLAGS) -o $@ $<
	$(if $(filter $@,$(CARVE_NEIGHBORS)),@$(OBJCOPY) --set-section-alignment .data=4 $@)
	$(if $(filter $@,$(SL_NOPAD)),@$(OBJCOPY) --set-section-alignment .text=4 $@)
	@printf "[$(GREEN) MIPS GNU Assembler $(NO_COL)]  $<\n"

$(BUILD_DIR)/%.o: %.bin
	@mkdir -p $(dir $@)
	@$(LD) -r -b binary -o $@ $<
	@printf "[$(PINK) Binary blob $(NO_COL)]  $<\n"

$(TARGET).bin: $(TARGET).elf
	@$(OBJCOPY) $(OBJCOPYFLAGS) $< $@
	@printf "[$(CYAN) GNU Objcopy $(NO_COL)]  $<\n"

# n64crc: Parasyte's snesrc CRC tool (uCON64's N64 algorithm), built for the host.
$(BUILD_DIR)/tools/n64crc: $(TOOLS_DIR)/n64crc.c
	@mkdir -p $(dir $@)
	@$(HOST_CC) -O2 -o $@ $<
	@printf "[$(CYAN) HOST CC $(NO_COL)]  $@\n"

$(TARGET).z64: $(TARGET).bin $(BUILD_DIR)/tools/n64crc
	@cp $< $@
	@$(BUILD_DIR)/tools/n64crc $@
	@printf "[$(CYAN) ROM built $(NO_COL)]  $@\n"

### Settings
.SECONDARY:
.PHONY: all clean default dirs distclean extract verify tools setup-ido assets
SHELL = /bin/bash -e -o pipefail
