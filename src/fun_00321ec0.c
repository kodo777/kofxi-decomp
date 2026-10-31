#include "symbols.h"
#include "divcheck.h"

/* FUN_00321ec0 0x321EC0, 176 bytes: decimal digit n of value */
int FUN_00321ec0(int value, int n)
{
    int tbl[10] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000 };
    return (value / tbl[n]) % 10;
}
