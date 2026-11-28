#pragma readonly_strings on   /* string literals in .rodata, as in the original build (docs/FILE-SPLITS.md) */
#include "symbols.h"
extern int g_1d11db8;
extern void FUN_00358350();
extern void FUN_003581e0();
typedef struct TaskR { char pad[0x10]; int *data; } TaskR;
extern TaskR *task_create(void (*fn)(), char *name, int id, int bufSize, int arg);
extern void FUN_003582d0();
void FUN_00358030(int a);
void FUN_00358140(int a);

/* FUN_00358030 0x358030, 272 bytes */
void FUN_00358030(int a)
{
    char buf[64];
    unsigned short i;
    int bit;
    task_initPool();
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    for (i = 0; i < 16; i++) {
        bit = 1 << i;
        if (g_9e9718 & bit) {
            g_9e9718 &= (bit ^ 0xFFFF) & 0xFFFF;
            if (i < 14) {
                g_9bec80 |= bit & 0xFFFF;
            }
            break;
        }
    }
    FUN_001297c8(buf, "PLUS\\NEW%02X.DAT", i);
    FUN_001a3db0(buf, g_1d11db8);
    *task_create(FUN_00358350, "NEW_CHALLENGER", 2, 4, 0)->data = 0;
    g_9ba220 = 0;
    scene_change((SceneFn)FUN_003581e0, a);
}
/* FUN_00358140 0x358140, 160 bytes */
void FUN_00358140(int a)
{
    char buf[64];
    task_initPool();
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    FUN_001297c8(buf, "PLUS\\NEW%02X.DAT", 16);
    FUN_001a3db0(buf, g_1d11db8);
    *task_create(FUN_00358350, "NEW_CHALLENGER", 2, 4, 0)->data = 0;
    g_9ba220 = 0;
    scene_change((SceneFn)FUN_003582d0, a);
}
