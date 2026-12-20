#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include <ultra64.h>
#include "saved_player_record.h"
#include <stddef.h>

/* The 512-byte EEPROM payload. Names use the existing six-byte packed format. */
typedef struct {
    u8 header[4];
    u8 rankedNames[20][6];
    u32 rankedValues[20];
    SavedPlayerRecord players[8];
    SavedPlayerProgress progress[8];
    u8 selectionA[8];
    u8 selectionB[8];
    u8 savedName[6];
    u8 savedSelection;
    u8 savedSetting;
    u8 packedNames[8][6];
    u8 menuBytesA[8];
    u8 menuBytesB[8];
    /* Byte-level settings remain opaque until their individual meanings are proven. */
    u8 optionBytes[16];
    s32 checksum;
} SaveData;

#define SAVE_OFFSET(field, offset) typedef char save_offset_##field[(offsetof(SaveData, field) == offset) ? 1 : -1]
SAVE_OFFSET(rankedNames, 0x4);
SAVE_OFFSET(rankedValues, 0x7C);
SAVE_OFFSET(players, 0xCC);
SAVE_OFFSET(progress, 0x16C);
SAVE_OFFSET(selectionA, 0x194);
SAVE_OFFSET(selectionB, 0x19C);
SAVE_OFFSET(savedName, 0x1A4);
SAVE_OFFSET(savedSelection, 0x1AA);
SAVE_OFFSET(savedSetting, 0x1AB);
SAVE_OFFSET(packedNames, 0x1AC);
SAVE_OFFSET(menuBytesA, 0x1DC);
SAVE_OFFSET(menuBytesB, 0x1E4);
SAVE_OFFSET(optionBytes, 0x1EC);
SAVE_OFFSET(checksum, 0x1FC);
typedef char save_size[(sizeof(SaveData) == 0x200) ? 1 : -1];

#define SAVE_FIELD_SIZE(field, size) typedef char save_size_##field[(sizeof(((SaveData *)0)->field) == size) ? 1 : -1]
SAVE_FIELD_SIZE(header, 4);
SAVE_FIELD_SIZE(rankedNames, 120);
SAVE_FIELD_SIZE(rankedValues, 80);
SAVE_FIELD_SIZE(players, 160);
SAVE_FIELD_SIZE(progress, 40);
SAVE_FIELD_SIZE(selectionA, 8);
SAVE_FIELD_SIZE(selectionB, 8);
SAVE_FIELD_SIZE(savedName, 6);
SAVE_FIELD_SIZE(savedSelection, 1);
SAVE_FIELD_SIZE(savedSetting, 1);
SAVE_FIELD_SIZE(packedNames, 48);
SAVE_FIELD_SIZE(menuBytesA, 8);
SAVE_FIELD_SIZE(menuBytesB, 8);
SAVE_FIELD_SIZE(optionBytes, 16);
SAVE_FIELD_SIZE(checksum, 4);

#undef SAVE_OFFSET
#undef SAVE_FIELD_SIZE

#endif
