#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H

#include "audio_voice.h"
#include <stddef.h>

/* Existing engine player and channel views shared with their storage owner. */
typedef struct {
    /* 0x00 */ u8 *ptr;
    /* 0x04 */ u8 data[4];
    /* 0x08 */ u8 *unk8;
    /* 0x0C */ u8 *unkC;
    /* 0x10 */ u8 *unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15[3];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C[8];
} EngChan;

typedef struct { s16 *buf; u32 size; u32 unk8; u32 type; s8 unk10; s8 padA[3]; } SeqSlot;

typedef struct EngPlayer {
    /* 0x000 */ struct EngPlayer *next;
    /* 0x004 */ void *clientData;
    /* 0x008 */ void *handler;
    /* 0x00C */ s32 callTime;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ void *synth;
    /* 0x018 */ VoiceBank *unk18;
    /* 0x01C */ EngVoice *voices;
    /* 0x020 */ s32 unk20[16];
    /* 0x060 */ s32 unk60[8];
    /* 0x080 */ s32 unk80;
    /* 0x084 */ s32 unk84;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ s32 unk90[16];
    /* 0x0D0 */ s32 unkD0[16];
    /* 0x110 */ EngChan chan[16];
    /* 0x350 */ SeqSlot **unk350;
    /* 0x354 */ u8 unk354[16];
    /* 0x364 */ u8 unk364[256];
} EngPlayer;

typedef char engine_channel_size[(sizeof(EngChan) == 0x24) ? 1 : -1];
typedef char engine_player_size[(sizeof(EngPlayer) == 0x464) ? 1 : -1];
#define PLAYER_OFFSET(field, offset) typedef char player_offset_##field[(offsetof(EngPlayer, field) == offset) ? 1 : -1]
PLAYER_OFFSET(next, 0x000);
PLAYER_OFFSET(clientData, 0x004);
PLAYER_OFFSET(handler, 0x008);
PLAYER_OFFSET(callTime, 0x00C);
PLAYER_OFFSET(unk10, 0x010);
PLAYER_OFFSET(synth, 0x014);
PLAYER_OFFSET(unk18, 0x018);
PLAYER_OFFSET(voices, 0x01C);
PLAYER_OFFSET(unk20, 0x020);
PLAYER_OFFSET(unk60, 0x060);
PLAYER_OFFSET(unk80, 0x080);
PLAYER_OFFSET(unk84, 0x084);
PLAYER_OFFSET(unk88, 0x088);
PLAYER_OFFSET(unk8C, 0x08C);
PLAYER_OFFSET(unk90, 0x090);
PLAYER_OFFSET(unkD0, 0x0D0);
PLAYER_OFFSET(chan, 0x110);
PLAYER_OFFSET(unk350, 0x350);
PLAYER_OFFSET(unk354, 0x354);
PLAYER_OFFSET(unk364, 0x364);

#undef PLAYER_OFFSET

#endif
