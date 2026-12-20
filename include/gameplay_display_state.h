#ifndef GAMEPLAY_DISPLAY_STATE_H
#define GAMEPLAY_DISPLAY_STATE_H

#include <ultra64.h>

/* Existing halfword states also addressed through the byte-oriented view. */
typedef union {
    s16 first;
    s16 words[14];
    u8 bytes[28];
} GameplayDisplayState;

#endif
