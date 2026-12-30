#include "symbols.h"

/* result_getResData 0x177F10, 32 bytes */
/* desc: Returns the unpacked data pointer of a resource index. */
ResTexHdr *result_getResData(unsigned short idx)
{
    return g_9ba580[idx];
}
