#ifndef EFFECT_SNAPSHOT_H
#define EFFECT_SNAPSHOT_H

#include <ultra64.h>

/* Rendering inputs captured by func_80097B74 and consumed by func_800A1E58.
 * The individual values' semantic names are not yet recovered. The two bytes
 * between flags and displayData are alignment space, not a recovered field. */
typedef struct {
    s16 values[24];                 /* 0x00..0x2E */
    u16 flags;                      /* 0x30 */
    u8 **displayData;                /* 0x34 */
} EffectRenderSnapshot;

#endif
