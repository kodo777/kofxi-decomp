#include "symbols.h"

/* FUN_00188ce0 0x188CE0, 128 bytes */
int FUN_00188ce0(char *p)
{
    int v;
    char c;
    if (!(*(unsigned char *)(p + 0x4a4) & 0x40)) return -1;
    if (*(int *)(p + 0x490) & 3) return -1;
    if (*(int *)(p + 0x494) & 0x08000400) return -1;
    v = *(int *)(p + 0x48c);
    if (v & 0x840) return -1;
    c = ((v & 0x780) != 0) ^ 1;
    return -c;
}
