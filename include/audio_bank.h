#ifndef AUDIO_BANK_H
#define AUDIO_BANK_H

#include <ultra64.h>

/* Existing per-frame manager layouts; opaque fields retain their original views. */
typedef struct { s32 unk0; s32 unk4; s32 unk8; } BLoop; /* 0xC */
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8  unk8;
    /* 0x09 */ u8  unk9;
    /* 0x0A */ u8  padA[2];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} BWav; /* 0x14 */

typedef struct {
    /* 0x000 */ BWav  wav[80];
    /* 0x640 */ s32   unk640[80];
    /* 0x780 */ s32   unk780[80];
    /* 0x8C0 */ s32   unk8C0[80];
    /* 0xA00 */ s32   unkA00[80];
    /* 0xB40 */ BLoop loop[80];
} BBank;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
} BPos; /* 0x8 */

typedef struct {
    /* 0x00 */ u8   pad0[8];
    /* 0x08 */ struct BSyn *unk8;
    /* 0x0C */ u8   padC[8];
    /* 0x14 */ u16  unk14;
    /* 0x16 */ u8   pad16[6];
    /* 0x1C */ BPos *unk1C;
    /* 0x20 */ f32  unk20;
    /* 0x24 */ s16  unk24;
    /* 0x26 */ s8   unk26;
    /* 0x27 */ u8   unk27;
    /* 0x28 */ s16  unk28;
    /* 0x2A */ u8   pad2A[2];
} BVoice; /* 0x2C */

#endif
