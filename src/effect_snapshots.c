#include "effect_snapshot.h"

typedef char effect_snapshot_size[(sizeof(EffectRenderSnapshot) == 0x38) ? 1 : -1];
typedef char effect_snapshot_flags_offset[
    ((unsigned)&((EffectRenderSnapshot *)0)->flags == 0x30) ? 1 : -1];
typedef char effect_snapshot_data_offset[
    ((unsigned)&((EffectRenderSnapshot *)0)->displayData == 0x34) ? 1 : -1];

/* Existing neighboring globals in address order, including the one-byte
 * pending-player value and snapshot count. IDO supplies their alignment gaps. */
s16 D_8015FE08;
u8 gPendingVersusAttackPlayer;
s16 D_8015FE0C;
s16 D_8015FE0E;
EffectRenderSnapshot D_8015FE10[64];
s16 D_80160C10;
u8 D_80160C12;
s16 D_80160C14;
s16 D_80160C16;
