#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void clearBuf_1de4380(void);
extern void FUN_00127120(void *, void *, int);
extern void FUN_0020d6c0(void *, void *);
extern void FUN_00300f30(void);
extern void FUN_00343460(void *);
extern void FUN_003433f0(void);
extern void FUN_003483b0(void);
extern void FUN_003480e0(void);
extern int g_1dfbe80;
extern char *g_3d4060;
extern char g_1dedddc0[];

/* FUN_00347550 0x347550, 240 bytes */
void FUN_00347550(void)
{
    int i;
    char *p;
    int off;

    g_1de4378 = g_1dfbe80;
    p = g_1dedddc0;
    clearBuf_1de4380();
    for (i = 0, off = 0; i < 5; i++) {
        FUN_00127120(g_3d4060 + off, p + 0x104, 0x20);
        FUN_00127120(g_3d4060 + off + 0x20, p + 0x124, 0x20);
        FUN_0020d6c0(g_3d4060 + off + 0x40, g_3d4060 + off + 0x20);
        p += 0xa4;
        off += 0x60;
    }
    FUN_00300f30();
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_003483b0, 1);
    FUN_00343460(FUN_003480e0);
}
