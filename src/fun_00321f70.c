#include "symbols.h"

/* director_getBankBase 0x321F70, 32 bytes */
/* desc: Returns the per-bank base index from the g_1dcf028 table, used to offset into control and sprite slot arrays. */
unsigned short director_getBankBase(int i)
{
    return g_1dcf028[i].v;
}
