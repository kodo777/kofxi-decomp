#include "symbols.h"

void FUN_0014d080(int a, int b);

/* FUN_0017a430 0x17A430, 112 bytes */
char *FUN_0017a430(short *p)
{
    signed char v = g_9bb600[p[1]];
    if (v == -1) {
        return (char *)p + 4;
    }
    FUN_0014d080(0, v & 0xff);
    g_9bb600[p[1]] = -1;
    return (char *)p + 4;
}
