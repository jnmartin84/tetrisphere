#ifndef FADING_SPRITE_EFFECT_H
#define FADING_SPRITE_EFFECT_H

#include <ultra64.h>
#include <stddef.h>

/* Screen-space quad: extent controls half-width/height; alpha is shifted by 8. */
typedef struct {
    s16 centerY;
    u16 remainingTicks;
    s32 extent;
    s32 alpha;
} FadingSpriteEffect;

typedef char fading_sprite_size[(sizeof(FadingSpriteEffect) == 12) ? 1 : -1];
typedef char fading_sprite_y[(offsetof(FadingSpriteEffect, centerY) == 0) ? 1 : -1];
typedef char fading_sprite_ticks[(offsetof(FadingSpriteEffect, remainingTicks) == 2) ? 1 : -1];
typedef char fading_sprite_extent[(offsetof(FadingSpriteEffect, extent) == 4) ? 1 : -1];
typedef char fading_sprite_alpha[(offsetof(FadingSpriteEffect, alpha) == 8) ? 1 : -1];

#endif
