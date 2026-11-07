#include "symbols.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0018cc50(int, int, int, void *);

/* FUN_0016cbd0 0x16CBD0, 176 bytes */
void FUN_0016cbd0(int *arg)
{
    char *obj = (char *)arg[4];
    int i;
    unsigned int t;
    FUN_0016b500(obj);
    *(unsigned int *)(obj + 0x48c) &= 0x80800801;
    *(unsigned int *)(obj + 0x48c) |= 0x800;
    *(unsigned int *)(obj + 0x48c) |= 0x20000000;
    FUN_0018cc50(*(unsigned short *)(obj + 0xea), 1, 4, obj);
    *(int *)(obj + 0x270) &= 0x600;
    i = actor_getSide(*(int *)(obj + 0xdc)) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
