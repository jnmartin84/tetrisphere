#ifndef VERSUS_ATTACK_SLOT_H
#define VERSUS_ATTACK_SLOT_H

#include <ultra64.h>
#include <stddef.h>

/* Existing complete record shared by attack-indicator rendering and dispatch. */
typedef struct {
    u8 unk0;
    u8 pad1;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} VersusAttackSlot;

typedef char versus_slot_size[(sizeof(VersusAttackSlot) == 18) ? 1 : -1];
typedef char versus_slot_unk0[(offsetof(VersusAttackSlot, unk0) == 0) ? 1 : -1];
typedef char versus_slot_pad1[(offsetof(VersusAttackSlot, pad1) == 1) ? 1 : -1];
typedef char versus_slot_unk2[(offsetof(VersusAttackSlot, unk2) == 2) ? 1 : -1];
typedef char versus_slot_unk4[(offsetof(VersusAttackSlot, unk4) == 4) ? 1 : -1];
typedef char versus_slot_unk5[(offsetof(VersusAttackSlot, unk5) == 5) ? 1 : -1];
typedef char versus_slot_unk6[(offsetof(VersusAttackSlot, unk6) == 6) ? 1 : -1];
typedef char versus_slot_unk8[(offsetof(VersusAttackSlot, unk8) == 8) ? 1 : -1];
typedef char versus_slot_unkA[(offsetof(VersusAttackSlot, unkA) == 10) ? 1 : -1];
typedef char versus_slot_unkC[(offsetof(VersusAttackSlot, unkC) == 12) ? 1 : -1];
typedef char versus_slot_unkE[(offsetof(VersusAttackSlot, unkE) == 14) ? 1 : -1];
typedef char versus_slot_unk10[(offsetof(VersusAttackSlot, unk10) == 16) ? 1 : -1];

#endif
