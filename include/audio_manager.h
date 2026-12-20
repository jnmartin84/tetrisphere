#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <ultra64.h>

typedef struct AMTask_s {
    void *data;             /* 0x0 */
    u8 pad04[0x6C];
    s16 type;               /* 0x70 */
    struct AMTask_s *self;  /* 0x74 */
    u8 pad78[0x18];
} AMTask;                   /* 0x90 */
typedef struct {
    void *ACMDList[2];      /* 0x0 */
    AMTask *audioInfo[3];   /* 0x8 */
    u8 pad14[4];            /* 0x14 align pad */
    OSThread thread;        /* 0x18 */
    OSMesgQueue frameMsgQ;  /* 0x1C8 */
    OSMesg frameMsgBuf[8];  /* 0x1E0 */
    OSMesgQueue replyMsgQ;  /* 0x200 */
    OSMesg replyMsgBuf[8];  /* 0x218 */
    ALGlobals g;           /* 0x238..0x283 */
} AM;

#endif
