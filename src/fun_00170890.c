#include "symbols.h"

extern void FUN_0016b500(void *);
extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

/* FUN_00170890 0x170890, 224 bytes */
void FUN_00170890(int *arg)
{
    char *obj = (char *)arg[4];
    int i;
    FUN_0016b500(obj);
    FUN_0016b700(obj);
    *(unsigned int *)(obj + 0x48c) &= 0x80800001;
    *(unsigned int *)(obj + 0x498) |= 0x10000000;
    i = (*(unsigned int *)(obj + 0xdc) & 0xc) >> 2;
    *(short *)(g_9bdb86 + (i & 0xff) * 0x248) = 600;
    *(int *)(obj + 0x270) &= 0x600;
    i = actor_getSide(*(int *)(obj + 0xdc)) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
