#include "symbols.h"

void FUN_00177de0(void);

typedef struct { int v[8]; } Ent32;

/* FUN_0017a5d0 0x17A5D0, 128 bytes */
void FUN_0017a5d0(void)
{
    int i;
    int j;
    Ent32 *p;

    g_9bd9d0 = 0xFF;
    g_9ba344 = 0;
    task_initPool();
    p = (Ent32 *)g_9ba240;
    for (i = 0; i < 80; i += 8) {
        for (j = 0; j < 8; j++)
            p->v[j] = 0;
        p++;
    }
    slots_releaseAll();
    FUN_00177de0();
}
