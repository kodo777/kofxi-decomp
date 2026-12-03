#include "symbols.h"

/* actor_readScriptU16 0x15ED00, 32 bytes */
/* desc: Reads a 16-bit value from a script cursor and advances it. */
unsigned short actor_readScriptU16(unsigned short **pp)
{
    unsigned short *p = *pp;
    *pp = p + 1;
    return *p;
}
