#include "symbols.h"

/* file_setPackSlot 0x32C890, 32 bytes */
/* desc: Stores a loaded resource block pointer in the given pack slot. */
void file_setPackSlot(int idx, int val)
{
    (&g_1dcf380)[idx] = val;
}
