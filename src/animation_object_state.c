#include "animation_object_state.h"
#include <stddef.h>

/* Shared live animation controls and loaded animation/mesh tables. */
AnimTable2F D_801033B8;

typedef char AnimationState_size[(sizeof(AnimTable2F) == 0xA0) ? 1 : -1];
typedef char AnimationObject_rate[(offsetof(Obj2F, unk2C) == 0x2C) ? 1 : -1];
typedef char AnimationState_unk4[(offsetof(AnimTable2F, unk4) == 0x4) ? 1 : -1];
typedef char AnimationState_unk14[(offsetof(AnimTable2F, unk14) == 0x14) ? 1 : -1];
typedef char AnimationState_unk18[(offsetof(AnimTable2F, unk18) == 0x18) ? 1 : -1];
typedef char AnimationState_unk1C[(offsetof(AnimTable2F, unk1C) == 0x1C) ? 1 : -1];
typedef char AnimationState_unk28[(offsetof(AnimTable2F, unk28) == 0x28) ? 1 : -1];
typedef char AnimationState_unk40[(offsetof(AnimTable2F, unk40) == 0x40) ? 1 : -1];
typedef char AnimationState_unk4C[(offsetof(AnimTable2F, unk4C) == 0x4C) ? 1 : -1];
typedef char AnimationState_unk6C[(offsetof(AnimTable2F, unk6C) == 0x6C) ? 1 : -1];
typedef char AnimationState_unk94[(offsetof(AnimTable2F, unk94) == 0x94) ? 1 : -1];
typedef char AnimationState_unk98[(offsetof(AnimTable2F, unk98) == 0x98) ? 1 : -1];
typedef char AnimationState_unk9C[(offsetof(AnimTable2F, unk9C) == 0x9C) ? 1 : -1];
