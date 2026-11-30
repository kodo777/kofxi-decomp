#include "symbols.h"

/* actor_resetColorEffect 0x189990, 16 bytes */
/* desc: Clears the colour effect code, timer and the neighbouring halfword at actor init. */
void actor_resetColorEffect(unsigned char *p)
{
    *(unsigned short *)(p + 0x4F8) = 0;
    *(unsigned short *)(p + 0x4FA) = 0;
    *(unsigned short *)(p + 0x4F6) = 0;
}
