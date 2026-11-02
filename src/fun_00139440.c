#include "symbols.h"

extern void side_flushPending(void);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_00139620(void);
extern void FUN_001394b0(int);
extern void FUN_00130800(void);
extern char s_3dc708[];
extern char g_4158b0;
extern char g_4158a8;

/* FUN_00139440 0x139440, 112 bytes */
void FUN_00139440(int arg)
{
    side_flushPending();
    g_4158b0 = 0;
    g_4158a8 = 0;
    task_create(FUN_00139620, s_3dc708, 9, 4, 0);
    FUN_00130800();
    scene_change(FUN_001394b0, arg);
}
