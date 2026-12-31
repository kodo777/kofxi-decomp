#include "symbols.h"
extern void menu_backgroundTask(void);
extern char s_3ef820[];

/* fun_00209730 0x209730, 112 bytes */
void FUN_00209730(void)
{
    task_initPool();
    g_1dde818 = 0;
    g_1dde800 = 4;
    g_1dde7f8 = 0;
    g_1dde820 = 1;
    scene_setCurrent((int)scene_OptionMenu);
    task_create(menu_backgroundTask, s_3ef820, 0, 0x34, 0);
}
