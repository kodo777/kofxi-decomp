#include "symbols.h"
#include "divcheck.h"

/* math_getDecimalDigit 0x321EC0, 176 bytes: decimal digit n of value */
/* desc: Returns the n-th decimal digit of a value using a powers-of-ten table. */
int math_getDecimalDigit(int value, int n)
{
    int tbl[10] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000 };
    return (value / tbl[n]) % 10;
}
