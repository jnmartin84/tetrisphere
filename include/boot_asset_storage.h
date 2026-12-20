#ifndef BOOT_ASSET_STORAGE_H
#define BOOT_ASSET_STORAGE_H

#include <ultra64.h>
#include <PR/libaudio.h>

/* The longest existing asset-error format can write its terminator at +40,
 * which is also the first byte of the neighboring audio heap descriptor. */
typedef union {
    u8 message[41];
    struct {
        u8 messagePrefix[40];
        ALHeap heap;
    } layout;
} BootAssetScratch;

#endif
