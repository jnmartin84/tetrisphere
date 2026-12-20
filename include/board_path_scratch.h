#ifndef BOARD_PATH_SCRATCH_H
#define BOARD_PATH_SCRATCH_H

#include <ultra64.h>

typedef struct { s16 unk0; s16 unk2; s16 unk4; } S02B4;
typedef struct { s16 x; s16 y; s16 z; s16 w; } NodeAFDEC;

/* Root position and the eight additional levels allowed by the search. */
typedef union {
    S02B4 origin;
    NodeAFDEC nodes[9];
} BoardPathScratch;

#endif
