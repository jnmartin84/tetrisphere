#ifndef FRONTEND_FONT_STORAGE_H
#define FRONTEND_FONT_STORAGE_H

#include "frontend_object_view.h"
#include "frontend_image.h"

typedef struct {
    UnkImg *img;      /* 0x00 */
    s16 widths[0x40]; /* 0x04 per-glyph proportional widths */
    s16 cellW;        /* 0x84 */
    s16 cellH;        /* 0x86 */
} Font; /* 0x88 */

#define FRONTEND_FONT_COUNT 5
#define FRONTEND_FONT_WORDS 170
#define FRONTEND_ANIMATION_SLOTS 15

/* The animation cache's -1 sentinel read aliases the final font word. */
typedef union {
    Font fonts[FRONTEND_FONT_COUNT];
    Obj *objectWords[FRONTEND_FONT_WORDS + FRONTEND_ANIMATION_SLOTS];
} FrontendFontStorage;

#endif
