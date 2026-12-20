#include <ultra64.h>

/* Existing scalar views in address order, 0x80160C18..0x80160C28.
 * Keep the background draw gate byte-sized; IDO supplies its alignment gap. */
s16 D_80160C18; /* Normalized geometry component. */
s16 D_80160C1A; /* Wrapping texture-coordinate phase. */
s16 D_80160C1C; /* Negated geometry component. */
u8 D_80160C1E;  /* Background draw gate. */
s16 D_80160C20; /* Negated geometry component. */
s16 D_80160C22; /* Negated geometry component. */
s16 D_80160C24; /* Negated geometry component. */
s16 D_80160C26; /* Result slot passed to func_800A9E6C. */
