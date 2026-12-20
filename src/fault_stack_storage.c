#include <ultra64.h>

/* Downward-growing fault stack; idle supplies base + 0x400 as its top. */
u8 faultThreadStack[0x400];
