#ifndef ANIMATION_OBJECT_STATE_H
#define ANIMATION_OBJECT_STATE_H

#include <ultra64.h>

/* Existing animation-object view shared by the state consumers. */
typedef struct Obj2F {
    u8 pad00[0x24];
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 pad30[0x10];
    f32 unk40;
    f32 unk44;
    u8 unk48;
    u8 unk49;
    u8 pad4A[0x226];
    f32 unk270;
} Obj2F;

/* The complementary live-control and animation-table views share one object. */
typedef struct AnimTable2F {
    u8 pad0[4];
    u8 *unk4;
    Obj2F *unk8;
    u16 unkC;
    u8 padE[0x10 - 0xE];
    f32 unk10;
    Obj2F *unk14;
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    s32 unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C;
    s32 unk40, unk44, unk48, unk4C, unk50;
    s32 unk54[6];
    Obj2F *unk6C[6];
    s32 unk84, unk88, unk8C, unk90, unk94, unk98;
    void *unk9C;
} AnimTable2F;

#endif
