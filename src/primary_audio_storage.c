#include "audio_bank.h"
#include <stddef.h>

/* Wavetable bank and sixteen voices supplied to the primary audio manager. */
BBank D_8010B7C8;
BVoice D_8010C6C8[16];

typedef char BWav_size[(sizeof(BWav) == 0x14) ? 1 : -1];
typedef char BLoop_size[(sizeof(BLoop) == 0xC) ? 1 : -1];
typedef char BBank_size[(sizeof(BBank) == 0xF00) ? 1 : -1];
typedef char BBank_buffers[(offsetof(BBank, unk640) == 0x640) ? 1 : -1];
typedef char BBank_sizes[(offsetof(BBank, unk780) == 0x780) ? 1 : -1];
typedef char BBank_loop_start[(offsetof(BBank, unk8C0) == 0x8C0) ? 1 : -1];
typedef char BBank_loop_end[(offsetof(BBank, unkA00) == 0xA00) ? 1 : -1];
typedef char BBank_loops[(offsetof(BBank, loop) == 0xB40) ? 1 : -1];
typedef char BVoice_size[(sizeof(BVoice) == 0x2C) ? 1 : -1];
