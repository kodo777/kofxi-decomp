#include "symbols.h"

extern char s_405640[];
extern char s_405658[];
extern int g_1d11db8;
extern void FUN_00358350();
extern void FUN_003582d0();
typedef struct TaskR { char pad[0x10]; int *data; } TaskR;
extern TaskR *task_create(void (*fn)(), char *name, int id, int bufSize, int arg);

/* FUN_00358140 0x358140, 160 bytes */
void FUN_00358140(int a)
{
    char buf[64];
    task_initPool();
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    FUN_001297c8(buf, s_405640, 16);
    FUN_001a3db0(buf, g_1d11db8);
    *task_create(FUN_00358350, s_405658, 2, 4, 0)->data = 0;
    g_9ba220 = 0;
    scene_change((SceneFn)FUN_003582d0, a);
}
