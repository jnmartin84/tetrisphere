#ifndef DISPLAY_RECORD_H
#define DISPLAY_RECORD_H

#include <ultra64.h>
#include <stddef.h>

/* Quad/triangle effect record used by func_800A742C; 256 live slots plus overflow. */
typedef struct {
    /* 0x00 */ s32 remainingTicks;
    /* 0x04 */ s8 board;
    /* 0x05 */ u8 active;
    /* 0x06 */ u8 vertexCount;
    /* 0x07 */ u8 unknown07;
    /* 0x08 */ u16 flags;
    /* 0x0A */ s16 localVertices[4][3];
    /* 0x22 */ s16 transformedVertices[4][3];
    /* 0x3A */ u8 unknown3A[2];
    /* 0x3C */ s32 position[3];
    /* 0x48 */ s32 velocity[3];
    /* 0x54 */ s32 rotation[3];
    /* 0x60 */ s32 rotationVelocity[3];
    /* 0x6C */ u8 colors[4][4];
    /* 0x7C */ u8 unknown7C[4];
    /* 0x80 */ Gfx geometryCommand;
    /* 0x88 */ s16 geometryTag;
    /* 0x8A */ u8 unknown8A[6];
    /* 0x90 */ Gfx combineCommand;
    /* 0x98 */ s16 combineTag;
    /* 0x9A */ u8 unknown9A[6];
    /* 0xA0 */ Gfx renderCommand;
    /* 0xA8 */ s16 renderTag;
    /* 0xAA */ u8 unknownAA[2];
    /* 0xAC */ s32 alpha;
    /* 0xB0 */ s32 alphaVelocity;
    /* 0xB4 */ s16 textureCoordinates[4][2];
    /* 0xC4 */ void *texture;
    /* 0xC8 */ void *palette;
} DisplayRecord;

#define DISPLAY_OFFSET(field, offset) typedef char display_offset_##field[(offsetof(DisplayRecord, field) == offset) ? 1 : -1]
DISPLAY_OFFSET(remainingTicks, 0x00);
DISPLAY_OFFSET(board, 0x04);
DISPLAY_OFFSET(active, 0x05);
DISPLAY_OFFSET(vertexCount, 0x06);
DISPLAY_OFFSET(unknown07, 0x07);
DISPLAY_OFFSET(flags, 0x08);
DISPLAY_OFFSET(localVertices, 0x0A);
DISPLAY_OFFSET(transformedVertices, 0x22);
DISPLAY_OFFSET(unknown3A, 0x3A);
DISPLAY_OFFSET(position, 0x3C);
DISPLAY_OFFSET(velocity, 0x48);
DISPLAY_OFFSET(rotation, 0x54);
DISPLAY_OFFSET(rotationVelocity, 0x60);
DISPLAY_OFFSET(colors, 0x6C);
DISPLAY_OFFSET(unknown7C, 0x7C);
DISPLAY_OFFSET(geometryCommand, 0x80);
DISPLAY_OFFSET(geometryTag, 0x88);
DISPLAY_OFFSET(unknown8A, 0x8A);
DISPLAY_OFFSET(combineCommand, 0x90);
DISPLAY_OFFSET(combineTag, 0x98);
DISPLAY_OFFSET(unknown9A, 0x9A);
DISPLAY_OFFSET(renderCommand, 0xA0);
DISPLAY_OFFSET(renderTag, 0xA8);
DISPLAY_OFFSET(unknownAA, 0xAA);
DISPLAY_OFFSET(alpha, 0xAC);
DISPLAY_OFFSET(alphaVelocity, 0xB0);
DISPLAY_OFFSET(textureCoordinates, 0xB4);
DISPLAY_OFFSET(texture, 0xC4);
DISPLAY_OFFSET(palette, 0xC8);
typedef char display_record_size[(sizeof(DisplayRecord) == 0xD0) ? 1 : -1];

#undef DISPLAY_OFFSET

#endif
