#include "symbols.h"

extern int FUN_001667f0();
extern int FUN_00166ba0();
extern int FUN_00164c60();
extern int FUN_0018ade0();

/* FUN_00166560 0x166560, 272 bytes */
int FUN_00166560(char *arg0, int arg1)
{
    unsigned short *p = (unsigned short *)((char *)(arg1 * 28) + (int)arg0 + 0x3ba);
    int r = 0;
    int v;
    r |= FUN_001667f0(arg0, p[0], p[2], *(unsigned char *)((char *)p + 8));
    r |= FUN_00166ba0(arg0);
    if (FUN_00164c60(arg0, p[0], 1) == 0) {
        r |= 1;
    }
    if (*(short *)(arg0 + 0x4fe) != 0) {
        r |= 1;
    }
    v = FUN_0018ade0(*(int *)(arg0 + 0xdc)) & 0xffff;
    if ((v & 0x20) && !(v & 4)) {
        r |= 1;
    }
    if ((v & 0x2000) && !(v & 0x400)) {
        r |= 1;
    }
    if ((v & 0x200) && (g_9bda70 & 3)) {
        r |= 1;
    }
    return r;
}
