#include "symbols.h"

/* fx_opSetSideFlag12_2 0x156C10, 48 bytes */
/* desc: identical body to fx_opSetSideFlag12; script op applying an h12 flag change to the owner's side. */
int fx_opSetSideFlag12_2(char *a, char *b)
{
    side_setH12FlagByIndex(*(int *)(b + 0xdc), *a);
    return 2;
}
