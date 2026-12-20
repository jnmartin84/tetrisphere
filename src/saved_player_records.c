/* Field views: storage is owned by SaveData in save_data.c. */
#include "saved_player_record.h"
#include <stddef.h>

/* Eight 20-byte records; the name view begins four bytes into each record. */
extern SavedPlayerRecord D_801029E4[8];

typedef char SavedPlayerRecord_size[(sizeof(SavedPlayerRecord) == 20) ? 1 : -1];
typedef char SavedPlayerRecord_name[(offsetof(SavedPlayerRecord, e8) == 4) ? 1 : -1];
typedef char SavedPlayerRecord_progress[(offsetof(SavedPlayerRecord, ee) == 10) ? 1 : -1];
