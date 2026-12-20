#include "frontend_graphics_view.h"
#include "graphics_frame.h"
#include <stddef.h>

/* Current/previous frame records, arena checkpoint and current graphics data. */
void *D_801028C8;
u8 *D_801028CC;
s32 D_801028D0;
FrontendGraphicsView *D_801028D4;

typedef char FrontendBgVertex_size[(sizeof(FrontendBgVertex) == 16) ? 1 : -1];
typedef char FrontendGraphicsView_size[(sizeof(FrontendGraphicsView) == sizeof(GraphicsFrameData)) ? 1 : -1];
typedef char FrontendGraphicsView_vertices[(offsetof(FrontendGraphicsView, vtx) == offsetof(GraphicsFrameData, vertexBuffer)) ? 1 : -1];
