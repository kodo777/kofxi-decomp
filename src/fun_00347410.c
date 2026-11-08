#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_0020d6c0(unsigned short *dst, unsigned short *src);
extern void FUN_00300f30(void);
extern void FUN_00343460(void *);
extern void clearBuf_1de4380(void);
extern char *g_3d4060;
extern char g_1dedddc0[];
extern void FUN_003433f0(void);
extern void FUN_003483b0(void);
extern void FUN_003480e0(void);

/* FUN_00347410 0x347410, 224 bytes */
void FUN_00347410(void)
{
    int i;
    char *p;
    int off;

    g_1de4378 = 0;
    p = g_1dedddc0;
    clearBuf_1de4380();
    for (i = 0, off = 0; i < 5; i++) {
        FUN_00127120(g_3d4060 + off, p + 0x104, 32);
        FUN_00127120(g_3d4060 + off + 0x20, p + 0x124, 32);
        FUN_0020d6c0((unsigned short *)(g_3d4060 + off + 0x40), (unsigned short *)(g_3d4060 + off + 0x20));
        p += 0xA4;
        off += 0x60;
    }
    FUN_00300f30();
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_003483b0, 1);
    FUN_00343460(FUN_003480e0);
}
