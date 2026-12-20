#ifndef AUDIO_VOICE_H
#define AUDIO_VOICE_H

#include <ultra64.h>

/* Shared existing engine layouts. Opaque fields remain unrecovered. */
struct EngSyn;
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ struct EngSyn *unk8;
    /* 0x0C */ u8 padC[0x10];
    /* 0x1C */ void *unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ s32 unk28;
} EngVoice; /* 0x2C */

/* The wavetable bank at EngPlayer+0x18 (D_8010C988).  Derived from how the ROM reads it in
 * func_8007C1BC and func_8007D620: a 0x14-strided record array at +0, a parallel pointer array
 * at +0x640, a parallel s32 array at +0x780, and a 0xC-strided loop-record array at +0xB40, all
 * indexed by the same voice number p->unk80. */
typedef struct { s16 *buf; s32 unk4; u8 unk8; u8 unk9; u8 padA[2]; s32 unkC; s32 unk10; } VoiceRec; /* 0x14 */
typedef struct { u32 unk0; u32 unk4; s32 unk8; } LoopRec;                                          /* 0x0C */
typedef struct {
    /* 0x000 */ VoiceRec recs[80];
    /* 0x640 */ void    *bufs[80];
    /* 0x780 */ s32      sizes[80];
    /* 0x8C0 */ u8       gap8C0[0xB40 - 0x8C0];
    /* 0xB40 */ LoopRec  loops[80];
} VoiceBank;

#endif
