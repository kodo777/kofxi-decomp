#include "symbols.h"

extern void FUN_0016b500(void *p);
extern void FUN_0018cc50(int a, int b, int c, void *d);
extern unsigned int actor_getSide(int a);
extern void FUN_0017ec50(void *p);
extern void FUN_00141b90(void *p);

/* FUN_0016c130 0x16C130, 192 bytes */
void FUN_0016c130(int *arg0)
{
    char *s = (char *)arg0[4];
    unsigned int t;
    unsigned int side;
    FUN_0016b500(s);
    t = *(unsigned int *)(s + 0x48C) & 0xA0800100;
    *(unsigned int *)(s + 0x48C) = t;
    *(unsigned int *)(s + 0x48C) = t | 0x20000100;
    FUN_0018cc50(*(unsigned short *)(s + 0xEA), 1, 1, s);
    *(unsigned int *)(s + 0x270) &= 0x600;
    side = actor_getSide(*(int *)(s + 0xDC)) & 0xFF;
    g_9bdb57[side * 0x248] = 0;
    *(unsigned int *)(s + 0x270) |= 0x4000;
    FUN_0017ec50(s);
    FUN_00141b90(s);
}
