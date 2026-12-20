#include "frontend_font_storage.h"
#include <stddef.h>

/* Current frontend result-page offset. */
s32 D_80102D00;

/* func_8004FBF8 initializes and displays eight single-player result values. */
s32 D_80102D08[8];

/* Secondary results use slots 1..6; the neighboring fault PC is a separate word. */
s32 D_80102D28[7];
u32 D_80102D44;

/* Five font records and the credits animation pointer view share one owner. */
FrontendFontStorage D_80102D48;

typedef char font_record_size[(sizeof(Font) == 0x88) ? 1 : -1];
typedef char font_image_offset[(offsetof(Font, img) == 0) ? 1 : -1];
typedef char font_widths_offset[(offsetof(Font, widths) == 4) ? 1 : -1];
typedef char font_cell_width_offset[(offsetof(Font, cellW) == 0x84) ? 1 : -1];
typedef char font_cell_height_offset[(offsetof(Font, cellH) == 0x86) ? 1 : -1];
typedef char font_view_size[(sizeof(Font) * FRONTEND_FONT_COUNT == 0x2A8) ? 1 : -1];
typedef char animation_cache_offset[(FRONTEND_FONT_WORDS * sizeof(Obj *) == 0x2A8) ? 1 : -1];
typedef char frontend_storage_size[(sizeof(FrontendFontStorage) == 0x2E4) ? 1 : -1];
