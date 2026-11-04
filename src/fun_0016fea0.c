#include "symbols.h"

extern void FUN_0016b700(void *);
extern int FUN_00189e50(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

/* FUN_0016fea0 0x16FEA0, 128 bytes */
void FUN_0016fea0(int *arg)
{
    char *obj = (char *)arg[4];
    int i;
    FUN_0016b700(obj);
    *(int *)(obj + 0x270) &= 0x600;
    *(int *)(obj + 0x270) |= 0x800;
    i = FUN_00189e50(*(int *)(obj + 0xdc)) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
