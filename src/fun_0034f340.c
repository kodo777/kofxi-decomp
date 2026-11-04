#include "symbols.h"

extern void FUN_002099d0(void *cb);
extern void FUN_0034f3d0(void);
extern void FUN_0034f360(void);

/* FUN_0034f340 0x34F340 */
void FUN_0034f340(void)
{
    g_1de4370 = 0;
    FUN_002099d0(FUN_0034f360);
}

/* 0x34F360 */
void FUN_0034f360(void)
{
    int buf[3];

    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = 1;
    buf[2] = 20;
    FUN_0020fe58(g_1ddeab8, 5136, buf, 12);
    FUN_00347260(FUN_0034f3d0);
}
