#include "hud_counter_state.h"
#include <stddef.h>

/* Previous displayed count and one animated HUD record per player. */
s32 D_80102C80;
HudCounterState D_80102C88[2];

typedef char HudCounterState_size[(sizeof(HudCounterState) == 0x34) ? 1 : -1];
typedef char HudCounterState_counter[(offsetof(HudCounterState, unk2C) == 0x2C) ? 1 : -1];
