#include "symbols.h"

/* fx_opSetSideFlag12 0x156BE0, 48 bytes */
/* desc: Script op that applies the h12 flag change named by its byte argument to the owner's side. */
int fx_opSetSideFlag12(char *a, char *b)
{
    side_setH12FlagByIndex(*(int *)(b + 0xdc), *a);
    return 2;
}
