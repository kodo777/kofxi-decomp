#include "symbols.h"

void FUN_001a56a0(int *a, int n)
{
    int rest = a[4] - n;
    int *p = pool_allocSlot9eb900();
    p[3] = 2;
    p[4] = rest;
    p[2] = a[2] + n;
    p[1] = a[1];
    p[0] = (int)a;
    a[4] = n;
    a[1] = (int)p;
}
