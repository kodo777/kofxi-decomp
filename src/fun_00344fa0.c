#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern void task_setOrCreate(void *, int);
extern void FUN_003447d0(void);
extern void FUN_00345020(void);

/* FUN_00344fa0 0x344FA0, 128 bytes */
void FUN_00344fa0(void)
{
    volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90;
    *t -= 1;
    if (*t == 0) {
        *(unsigned short *)g_3d4050 = 0xFFFF;
        *(unsigned short *)g_3d4058 = 0xFFFF;
        task_setOrCreate(FUN_003447d0, 1);
        FUN_002099d0(FUN_00345020);
        FUN_00345020();
    }
}
