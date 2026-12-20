#include <ultra64.h>

/* DMA completion, current graphics pointers, arena cursors and scheduler messages. */
OSMesg D_800F22B0;
Gfx *D_800F22B4;
void *D_800F22B8;
void *D_800F22BC;
u8 *D_800F22C0;
u8 *D_800F22C4;
OSMesgQueue D_800F22C8;
OSMesg D_800F22E0[8];
