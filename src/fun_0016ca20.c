#include "symbols.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

/* FUN_0016ca20 0x16CA20, 144 bytes */
void FUN_0016ca20(int *arg)
{
    char *obj = (char *)arg[4];
    int i;
    unsigned int t;
    FUN_0016b500(obj);
    t = *(unsigned int *)(obj + 0x48c) & 0xA0A00000;
    *(unsigned int *)(obj + 0x48c) = t;
    *(unsigned int *)(obj + 0x48c) = t | 0x20200000;
    *(int *)(obj + 0x270) &= 0x600;
    i = actor_getSide(*(int *)(obj + 0xdc)) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
