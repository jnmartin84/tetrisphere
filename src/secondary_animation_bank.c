#include "audio_bank.h"

/* The second animation player uses this bank and shares D_8010D888 voices. */
BBank D_8010ED08;

typedef char SecondaryAnimationBank_size[(sizeof(BBank) == 0xF00) ? 1 : -1];
