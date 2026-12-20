#include <ultra64.h>
#include "hud_counter_state.h"
#include <stddef.h>

/* Scratch rotation reused for the two menu model transforms. */
f32 D_80102C40[4][4];

/* The one-based HUD views start before the first actual record. */
typedef char HudCounterState_view64[((s32)offsetof(HudCounterState, unk10) -
    (s32)sizeof(HudCounterState) == -0x24) ? 1 : -1];
typedef char HudCounterState_view6C[((s32)offsetof(HudCounterState, unk18) -
    (s32)sizeof(HudCounterState) == -0x1C) ? 1 : -1];
