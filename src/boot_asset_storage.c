#include "boot_asset_storage.h"
#include <stddef.h>

BootAssetScratch D_800F2300;
OSThread mainThread;
OSThread idleThread;
OSThread schedThread;

typedef char boot_heap_offset[(offsetof(BootAssetScratch, layout.heap) == 40) ? 1 : -1];
typedef char boot_asset_scratch_size[(sizeof(BootAssetScratch) == 56) ? 1 : -1];
