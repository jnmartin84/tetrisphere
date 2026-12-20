#include <ultra64.h>

/* Command/reply queues and their eight-message buffers. Other audio queues
 * also share these buffers; preserve that existing initialization behavior. */
OSMesgQueue D_80104B10;
OSMesg D_80104B28[8];
OSMesgQueue D_80104B48;
OSMesg D_80104B60[8];
