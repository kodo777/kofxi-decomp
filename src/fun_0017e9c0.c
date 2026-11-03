#include "symbols.h"

extern void *FUN_0019f590(void *p, int v, int n);
extern void FUN_0017e980(unsigned char *p);

/* fun_0017e9c0 0x17E9C0, 112 bytes */
void FUN_0017e9c0(unsigned char *p)
{
    *(short *)(p + 0x50C) = 0;
    *(int *)(p + 0x510) = 0;
    *(int *)(p + 0x518) = 0;
    *(int *)(p + 0x51C) = 0;
    FUN_0019f590(p + 0x520, 0, 16);
    *(int *)(p + 0x530) = 0;
    *(short *)(p + 0x534) = 0;
    *(int *)(p + 0x538) = 0;
    *(short *)(p + 0x53C) = 0;
    *(signed char *)(p + 0x57C) = -1;
    *(unsigned char *)(p + 0x57F) = 0;
    FUN_0017e980(p);
}
