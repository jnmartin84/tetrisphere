#ifndef AUDIO_SEQUENCE_H
#define AUDIO_SEQUENCE_H

#include "audio_bank.h"
#include <stddef.h>

struct BSynth;

/* Combined existing sequencer/tick and loader views. Unknown bytes stay opaque. */
typedef struct {
    /* 0x0000 */ s32    unk0;
    /* 0x0004 */ u8     pad4[0x10];
    /* 0x0014 */ struct BSynth *synth;
    /* 0x0018 */ u8     pad18[0x410];
    /* 0x0428 */ u8     idx[16];
    /* 0x0438 */ BBank *bank;
    /* 0x043C */ u8    *voices;
    /* 0x0440 */ s32    nvoice;
    /* 0x0444 */ u8    *unk444;
    /* 0x0448 */ u8    *unk448;
    /* 0x044C */ u32    unk44C;
    /* 0x0450 */ u8     state;
    /* 0x0451 */ u8     pad451[3];
    /* 0x0454 */ u8     strm[0x1010];
    /* 0x1464 */ u8     ring[0x100];
    /* 0x1564 */ u16    rd;
    /* 0x1566 */ u16    wr;
    /* 0x1568 */ u32    ctr;
    /* 0x156C */ u8     unk156C;
    /* 0x156D */ u8     unk156D;
    /* 0x156E */ u8     unk156E;
    /* 0x156F */ u8     pad156F;
    /* 0x1570 */ s32    unk1570;
    /* 0x1574 */ s32    tempo;
    /* 0x1578 */ s16    vol;
    /* 0x157A */ u16    unk157A;
    /* 0x157C */ u16    unk157C;
    /* 0x157E */ u16    unk157E;
    /* 0x1580 */ u8     unk1580;
    /* 0x1581 */ u8     unk1581;
    /* 0x1582 */ u8     delay;
    /* 0x1583 */ u8     volDirty;
    /* 0x1584 */ u16    unk1584;
    /* 0x1586 */ u16    unk1586;
    /* 0x1588 */ u8     panDirty;
    /* 0x1589 */ s8     pan;
    /* 0x158A */ u8     loopFlag;
    /* 0x158B */ u8     pad158B;
    /* 0x158C */ u8    *unk158C;
    /* 0x1590 */ u8     pad1590[4];
    /* 0x1594 */ u8     wbFlag;
    /* 0x1595 */ u8     unk1595;
} AudioSequenceContext;

#define SEQUENCE_OFFSET(field, offset) typedef char sequence_offset_##field[(offsetof(AudioSequenceContext, field) == offset) ? 1 : -1]
SEQUENCE_OFFSET(unk0, 0x0000);
SEQUENCE_OFFSET(pad4, 0x0004);
SEQUENCE_OFFSET(synth, 0x0014);
SEQUENCE_OFFSET(pad18, 0x0018);
SEQUENCE_OFFSET(idx, 0x0428);
SEQUENCE_OFFSET(bank, 0x0438);
SEQUENCE_OFFSET(voices, 0x043C);
SEQUENCE_OFFSET(nvoice, 0x0440);
SEQUENCE_OFFSET(unk444, 0x0444);
SEQUENCE_OFFSET(unk448, 0x0448);
SEQUENCE_OFFSET(unk44C, 0x044C);
SEQUENCE_OFFSET(state, 0x0450);
SEQUENCE_OFFSET(pad451, 0x0451);
SEQUENCE_OFFSET(strm, 0x0454);
SEQUENCE_OFFSET(ring, 0x1464);
SEQUENCE_OFFSET(rd, 0x1564);
SEQUENCE_OFFSET(wr, 0x1566);
SEQUENCE_OFFSET(ctr, 0x1568);
SEQUENCE_OFFSET(unk156C, 0x156C);
SEQUENCE_OFFSET(unk156D, 0x156D);
SEQUENCE_OFFSET(unk156E, 0x156E);
SEQUENCE_OFFSET(pad156F, 0x156F);
SEQUENCE_OFFSET(unk1570, 0x1570);
SEQUENCE_OFFSET(tempo, 0x1574);
SEQUENCE_OFFSET(vol, 0x1578);
SEQUENCE_OFFSET(unk157A, 0x157A);
SEQUENCE_OFFSET(unk157C, 0x157C);
SEQUENCE_OFFSET(unk157E, 0x157E);
SEQUENCE_OFFSET(unk1580, 0x1580);
SEQUENCE_OFFSET(unk1581, 0x1581);
SEQUENCE_OFFSET(delay, 0x1582);
SEQUENCE_OFFSET(volDirty, 0x1583);
SEQUENCE_OFFSET(unk1584, 0x1584);
SEQUENCE_OFFSET(unk1586, 0x1586);
SEQUENCE_OFFSET(panDirty, 0x1588);
SEQUENCE_OFFSET(pan, 0x1589);
SEQUENCE_OFFSET(loopFlag, 0x158A);
SEQUENCE_OFFSET(pad158B, 0x158B);
SEQUENCE_OFFSET(unk158C, 0x158C);
SEQUENCE_OFFSET(pad1590, 0x1590);
SEQUENCE_OFFSET(wbFlag, 0x1594);
SEQUENCE_OFFSET(unk1595, 0x1595);
typedef char sequence_context_size[(sizeof(AudioSequenceContext) == 0x1598) ? 1 : -1];

#undef SEQUENCE_OFFSET

#endif
