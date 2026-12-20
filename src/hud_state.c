#include "hud_state.h"
#include <stddef.h>

/* Shared HUD image pointers and display state; unknown storage stays explicit. */
S103210 D_80103210;

typedef char HudState_size[(sizeof(S103210) == 0x1A0) ? 1 : -1];
typedef char HudState_unk10[(offsetof(S103210, unk10) == 0x10) ? 1 : -1];
typedef char HudState_unk14[(offsetof(S103210, unk14) == 0x14) ? 1 : -1];
typedef char HudState_padE4[(offsetof(S103210, padE4) == 0xE4) ? 1 : -1];
typedef char HudState_unk148[(offsetof(S103210, unk148) == 0x148) ? 1 : -1];
typedef char HudState_unk14C[(offsetof(S103210, unk14C) == 0x14C) ? 1 : -1];
typedef char HudState_unk150[(offsetof(S103210, unk150) == 0x150) ? 1 : -1];
typedef char HudState_unk154[(offsetof(S103210, unk154) == 0x154) ? 1 : -1];
typedef char HudState_unk164[(offsetof(S103210, unk164) == 0x164) ? 1 : -1];
typedef char HudState_unk178[(offsetof(S103210, unk178) == 0x178) ? 1 : -1];
typedef char HudState_unk192[(offsetof(S103210, unk192) == 0x192) ? 1 : -1];
typedef char HudState_unk19A[(offsetof(S103210, unk19A) == 0x19A) ? 1 : -1];
typedef char HudState_unk19C[(offsetof(S103210, unk19C) == 0x19C) ? 1 : -1];
