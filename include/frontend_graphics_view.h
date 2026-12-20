#ifndef FRONTEND_GRAPHICS_VIEW_H
#define FRONTEND_GRAPHICS_VIEW_H

#include <ultra64.h>

/* Existing frontend view of GraphicsFrameData, relative to its workspace. */
typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} FrontendBgVertex; /* 0x10 — matches Vtx_t */

typedef struct {
    u8 pad0[0x1000];
    Mtx proj;          /* 0x1000 */
    Mtx mv;            /* 0x1040 */
    u8 pad1080[0x804];
    FrontendBgVertex *vtx;        /* 0x1884 */
} FrontendGraphicsView;

#endif
