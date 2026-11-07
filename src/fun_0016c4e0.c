#include "symbols.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0018cc50(int, int, int, void *);

/* FUN_0016c4e0 0x16C4E0, 176 bytes */
void FUN_0016c4e0(int *arg)
{
    char *obj = (char *)arg[4];
    int i;
    unsigned int t;
    FUN_0016b500(obj);
    t = *(unsigned int *)(obj + 0x48c) & 0x80800400;
    *(unsigned int *)(obj + 0x48c) = t;
    *(unsigned int *)(obj + 0x48c) = t | 0x400;
    FUN_0018cc50(*(unsigned short *)(obj + 0xea), 0, 3, obj);
    *(int *)(obj + 0x270) &= 0x600;
    i = actor_getSide(*(int *)(obj + 0xdc)) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    *(int *)(obj + 0x270) |= 0x4000;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
