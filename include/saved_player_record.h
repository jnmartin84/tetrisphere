#ifndef SAVED_PLAYER_RECORD_H
#define SAVED_PLAYER_RECORD_H

#include <ultra64.h>

/* Existing Row layout: two timing halfwords, packed name, progress bytes. */
typedef struct {
    s16 f0;
    s16 f2;
    u8 e8[6];
    u8 ee[10];
} SavedPlayerRecord;

/* Existing Row5 layout: one byte for each of five game modes. */
typedef struct {
    u8 c[5];
} SavedPlayerProgress;

#endif
