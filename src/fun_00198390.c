#include "symbols.h"

/* file_isUnpackDone 0x198390, 32 bytes */
/* desc: returns the unpack-finished flag bit */
signed char file_isUnpackDone(void)
{
    return g_9baf65 & 1;
}
