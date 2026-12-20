#ifndef FRONTEND_IMAGE_H
#define FRONTEND_IMAGE_H

#include <ultra64.h>

typedef struct {
    u16 width;
    u16 height;
    u16 fmt; /* 0=RGBA16, 1=I4, 2=IA8, 3=CI8 */
    u16 pad;
    u8 data[1];
} UnkImg;

#endif
