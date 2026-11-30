#include "symbols.h"

/* director_getBankSpriteBase 0x322AE0, 32 bytes */
/* desc: Returns the first sprite slot index of a director bank. */
unsigned short director_getBankSpriteBase(int i)
{
    return g_1dcf018[i].v;
}
