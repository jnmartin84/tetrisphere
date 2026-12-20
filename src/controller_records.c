#include <ultra64.h>

/* SDK records for the four controller ports; keep target layout explicit. */
typedef char controller_status_size[(sizeof(OSContStatus) == 4) ? 1 : -1];
typedef char controller_pad_size[(sizeof(OSContPad) == 6) ? 1 : -1];
typedef char controller_status_errno_offset[
    ((unsigned)&((OSContStatus *)0)->errno == 3) ? 1 : -1];

OSContStatus D_80102580[4];
OSContPad D_80102590[4];
