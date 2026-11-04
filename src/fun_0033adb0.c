#include "symbols.h"

extern unsigned char g_9cb249;
extern int FUN_00128ef8(void);
extern void FUN_001543f0(int a);
extern void FUN_0014b510(char a);

/* FUN_0033adb0 0x33ADB0, 128 bytes */
void FUN_0033adb0(void)
{
    int r;
    if (g_9cb249 == 17) {
        do {
            r = FUN_00128ef8() % 17;
        } while (r == g_92f340);
        task_initPool();
        FUN_001543f0(r);
        FUN_0014b510(g_92f340);
    }
}
