#include "audio_command.h"
#include <stddef.h>

/* Command records sent by the audio engine's two request paths. */
AudioCmd D_80104BF0;
AudioCmd D_80104BF8;

typedef char AudioCmd_size[(sizeof(AudioCmd) == 8) ? 1 : -1];
typedef char AudioCmd_argument[(offsetof(AudioCmd, unk4) == 4) ? 1 : -1];
