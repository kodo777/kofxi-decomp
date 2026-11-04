#include "symbols.h"

extern void FUN_0016b500(void *);
extern int FUN_00189e50(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

/* FUN_0016c8f0 0x16C8F0, 144 bytes */
void FUN_0016c8f0(int *arg)
{
    char *obj = (char *)arg[4];
    int i;
    unsigned int t;
    FUN_0016b500(obj);
    t = *(unsigned int *)(obj + 0x48c) & 0xA0880000;
    *(unsigned int *)(obj + 0x48c) = t;
    *(unsigned int *)(obj + 0x48c) = t | 0x20080000;
    *(int *)(obj + 0x270) &= 0x600;
    i = FUN_00189e50(*(int *)(obj + 0xdc)) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
