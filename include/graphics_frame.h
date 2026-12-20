#ifndef GRAPHICS_FRAME_H
#define GRAPHICS_FRAME_H

#include <ultra64.h>
#include <PR/sched.h>

/* Partial recovery of the two alternating frame records. The workspace is
 * used for matrices and vertices through several mode-specific views; its
 * complete layout and the reserved bytes are not yet known. */
typedef struct {
    u8 workspace[0x1880];           /* RSP segment 2, matrices and vertices */
    Gfx *displayListStart;          /* 0x1880 */
    Vtx *vertexBuffer;              /* 0x1884, initializes the vertex cursor */
} GraphicsFrameData;

typedef struct {
    OSScTask task;                  /* 0x0000 */
    u8 unknown58[0x10];             /* 0x0058 */
    GraphicsFrameData graphics;     /* 0x0068 */
    OSScMsg completionMessage;      /* 0x18F0, only type is recovered */
    void *framebuffer;              /* 0x1910 */
    u8 unknown1914[4];              /* 0x1914 */
} GraphicsFrame;

extern GraphicsFrame D_800FACC0[2];

/* Original labels inside the allocation, retained for address provenance. */
extern Vtx *D_800FC5AC;             /* D_800FACC0[0].graphics.vertexBuffer */
extern void *D_800FC5D0;            /* D_800FACC0[0].framebuffer */
extern Gfx *D_800FDEC0;             /* D_800FACC0[1].graphics.displayListStart */

#endif
