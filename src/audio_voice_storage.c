#include "audio_voice.h"
#include <stddef.h>

/* The sequence player's existing wavetable bank and sixteen synthesizer voices. */
VoiceBank D_8010C988;
EngVoice D_8010D888[16];

typedef char VoiceRec_size[(sizeof(VoiceRec) == 0x14) ? 1 : -1];
typedef char LoopRec_size[(sizeof(LoopRec) == 0xC) ? 1 : -1];
typedef char VoiceBank_size[(sizeof(VoiceBank) == 0xF00) ? 1 : -1];
typedef char VoiceBank_bufs[(offsetof(VoiceBank, bufs) == 0x640) ? 1 : -1];
typedef char VoiceBank_sizes[(offsetof(VoiceBank, sizes) == 0x780) ? 1 : -1];
typedef char VoiceBank_loops[(offsetof(VoiceBank, loops) == 0xB40) ? 1 : -1];
typedef char EngVoice_size[(sizeof(EngVoice) == 0x2C) ? 1 : -1];
typedef char EngVoice_synth[(offsetof(EngVoice, unk8) == 8) ? 1 : -1];
typedef char EngVoice_bank[(offsetof(EngVoice, unk1C) == 0x1C) ? 1 : -1];
