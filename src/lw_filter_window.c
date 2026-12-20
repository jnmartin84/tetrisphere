#include "lw_filter.h"
#include <stddef.h>

/* lwFilterW retains 64 prior samples and decodes blocks of 128 samples. */
LwFilterWindow D_8010FC10;

typedef char LwFilterWindow_size[(sizeof(LwFilterWindow) == 0x180) ? 1 : -1];
typedef char LwFilterWindow_samples[(offsetof(LwFilterWindow, samples) == 0x80) ? 1 : -1];
