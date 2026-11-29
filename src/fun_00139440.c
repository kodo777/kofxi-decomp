#include "symbols.h"
extern void menu_resetSelectTimers(void);
extern char s_3dc708[];
extern char g_4158b0;
extern char g_4158a8;

/* scene_OrderSelect 0x139440, 112 bytes */
/* desc: scene entry that creates the "OrderDirector" task and changes to the order select loop */
void scene_OrderSelect(int arg)
{
    side_flushPending();
    g_4158b0 = 0;
    g_4158a8 = 0;
    task_create(scene_OrderSelectDirectorTask, s_3dc708, 9, 4, 0);
    menu_resetSelectTimers();
    scene_change(scene_OrderSelectLoop, arg);
}
