#include "symbols.h"

extern void FUN_00127120(void);

/* mem_copy 0x19F580, 16 bytes */
/* desc: Thin wrapper that forwards its arguments to FUN_00127120, which callers use as a memcpy (destination, source, size). */
void mem_copy(void)
{
    FUN_00127120();
}
