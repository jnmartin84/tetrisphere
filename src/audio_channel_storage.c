#include "audio_event.h"
#include "audio_manager.h"
#include <stddef.h>

/* One assigned channel per pair of the sixteen engine voices. */
u8 D_80104C08[8];

/* Sixteen delayed calls tracked by func_8007D4A4/func_8007D554/func_8007D5E0. */
Entry D_80104C10[16];

typedef char AudioEvent_size[(sizeof(Entry) == 0xC) ? 1 : -1];
typedef char AudioEvent_delay[(offsetof(Entry, unkA) == 0xA) ? 1 : -1];

/* Audio manager aggregate, including its actual synthesizer state. */
AM D_80104CD0;

typedef char AM_size[(sizeof(AM) == 0x288) ? 1 : -1];
typedef char AMTask_size[(sizeof(AMTask) == 0x90) ? 1 : -1];
typedef char AM_globals_size[(sizeof(ALGlobals) == 0x4C) ? 1 : -1];
typedef char AM_audioInfo[(offsetof(AM, audioInfo) == 0x8) ? 1 : -1];
typedef char AM_thread[(offsetof(AM, thread) == 0x18) ? 1 : -1];
typedef char AM_frameMsgQ[(offsetof(AM, frameMsgQ) == 0x1C8) ? 1 : -1];
typedef char AM_frameMsgBuf[(offsetof(AM, frameMsgBuf) == 0x1E0) ? 1 : -1];
typedef char AM_replyMsgQ[(offsetof(AM, replyMsgQ) == 0x200) ? 1 : -1];
typedef char AM_replyMsgBuf[(offsetof(AM, replyMsgBuf) == 0x218) ? 1 : -1];
typedef char AM_g[(offsetof(AM, g) == 0x238) ? 1 : -1];
typedef char AM_outputRate[(offsetof(AM, g) + offsetof(ALGlobals, drvr) + offsetof(ALSynth, outputRate) == 0x27C) ? 1 : -1];
