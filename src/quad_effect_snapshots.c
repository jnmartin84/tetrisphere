#include "quad_effect_snapshot.h"

typedef char quad_snapshot_size[(sizeof(QuadEffectSnapshot) == 0x54) ? 1 : -1];
typedef char quad_snapshot_texture_offset[
    ((unsigned)&((QuadEffectSnapshot *)0)->unk30 == 0x30) ? 1 : -1];
typedef char quad_snapshot_address_offset[
    ((unsigned)&((QuadEffectSnapshot *)0)->unk50 == 0x50) ? 1 : -1];

QuadEffectSnapshot D_8015FB48[8];
