#include "graphics_frame.h"

/* Compile-time checks use the target ABI, not the host compiler's layout. */
#define CHECK_OFFSET(member, offset) \
    typedef char graphics_frame_##member[((unsigned)&((GraphicsFrame *)0)->member == (offset)) ? 1 : -1]
CHECK_OFFSET(task, 0x0000);
CHECK_OFFSET(unknown58, 0x0058);
CHECK_OFFSET(graphics, 0x0068);
CHECK_OFFSET(completionMessage, 0x18F0);
CHECK_OFFSET(framebuffer, 0x1910);
CHECK_OFFSET(unknown1914, 0x1914);
typedef char graphics_frame_size[(sizeof(GraphicsFrame) == 0x1918) ? 1 : -1];
#undef CHECK_OFFSET

typedef char graphics_data_display_list[((unsigned)&((GraphicsFrameData *)0)->displayListStart == 0x1880) ? 1 : -1];
typedef char graphics_data_vertex_buffer[((unsigned)&((GraphicsFrameData *)0)->vertexBuffer == 0x1884) ? 1 : -1];
typedef char graphics_data_size[(sizeof(GraphicsFrameData) == 0x1888) ? 1 : -1];

GraphicsFrame D_800FACC0[2];
