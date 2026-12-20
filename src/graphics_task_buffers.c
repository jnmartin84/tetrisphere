#include <ultra64.h>

/* Buffers supplied to the Fast3D task by buildAndSubmitGraphicsTasks. */
u64 D_80103A00[OS_YIELD_DATA_SIZE / sizeof(u64)];
u64 D_80104300[SP_DRAM_STACK_SIZE64];

typedef char YieldBuffer_size[(sizeof(D_80103A00) == 0x900) ? 1 : -1];
typedef char DramStack_size[(sizeof(D_80104300) == 0x400) ? 1 : -1];
