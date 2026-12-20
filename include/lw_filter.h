#ifndef LW_FILTER_H
#define LW_FILTER_H

#include <ultra64.h>

typedef struct {
    s16 history[64];
    s16 samples[128];
} LwFilterWindow;

#endif
