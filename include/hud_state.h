#ifndef HUD_STATE_H
#define HUD_STATE_H

#include <ultra64.h>

/* Shared existing HUD layout. Byte arrays retain unrecovered storage; they
 * are not all claims of alignment padding. Added fields follow direct aliases. */
typedef struct {
    u8 pad0[0xC];
    void *unkC;
    u8 *unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    void *unk20;
    void *unk24;
    void *unk28;
    void *unk2C;
    void *unk30;
    void *unk34;
    void *unk38;
    u8 pad3C[0x44 - 0x3C];
    void *unk44;
    void *unk48;
    void *unk4C;
    void *unk50;
    void *unk54;
    void *unk58;
    void *unk5C;
    void *unk60;
    void *unk64;
    u8 pad68[0xCC - 0x68];
    void *unkCC;
    void *unkD0;
    void *unkD4;
    void *unkD8;
    void *unkDC;
    void *unkE0;
    u8 padE4[0x13C - 0xE4];
    void *unk13C;
    void *unk140;
    u8 pad144[4];
    u8 *unk148;
    u8 *unk14C;
    u8 *unk150;
    u8 *unk154;
    u8 pad158[0x160 - 0x158];
    void *unk160;
    s32 unk164;
    u8 pad168[0x178 - 0x168];
    s32 unk178;
    u8 pad17C[0x190 - 0x17C];
    s16 unk190;
    s16 unk192;
    u16 unk194;
    u8 pad196[0x19A - 0x196];
    s16 unk19A;
    u16 unk19C;
} S103210;

#endif
