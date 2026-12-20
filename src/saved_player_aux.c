/* Field views: storage is owned by SaveData in save_data.c. */
#include "saved_player_record.h"
#include <stddef.h>

/* Five per-mode progress bytes and saved selection bytes for eight players. */
extern SavedPlayerProgress D_80102A84[8];
extern u8 D_80102AAC[8];
extern u8 D_80102AB4[8];
extern u8 D_80102ABC[6];
extern u8 D_80102AC2;
extern u8 D_80102AC3;
/* Eight six-byte slots initialized by the save-data reset routine. */
extern u8 D_80102AC4[8 * 6];

typedef char SavedPlayerProgress_size[(sizeof(SavedPlayerProgress) == 5) ? 1 : -1];
