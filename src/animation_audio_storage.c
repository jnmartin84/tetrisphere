#include "audio_bank.h"

/* The first animation audio player's bank and sixteen voices. */
BBank D_8010DB48;
BVoice D_8010EA48[16];

typedef char AnimationBank_size[(sizeof(BBank) == 0xF00) ? 1 : -1];
typedef char AnimationVoice_size[(sizeof(BVoice) == 0x2C) ? 1 : -1];
