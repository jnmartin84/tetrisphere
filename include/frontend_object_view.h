#ifndef FRONTEND_OBJECT_VIEW_H
#define FRONTEND_OBJECT_VIEW_H

#include <ultra64.h>

typedef struct {
    u8 pad[0x24];
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 pad30[0x18];
    u8 unk48;
} Obj;

#endif
