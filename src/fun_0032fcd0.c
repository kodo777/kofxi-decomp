#include "symbols.h"
extern void gfx_initUiTextureSlots(int);
extern void menu_loadGraphics(int, int);
extern void menu_headerTask(void);

typedef struct S32fcd0 {
    char pad0[1];
    char f1;
    short f2;
    short f4;
} S32fcd0;
extern char s_404648[];

/* fun_0032fcd0 0x32FCD0, 112 bytes */
/* desc: Loads the menu graphics and creates the shared task that runs behind the menu screens. */
void menu_createBackdropTask(void)
{
    S32fcd0 *p;
    menu_loadGraphics(0, 0);
    menu_loadGraphics(0, 1);
    gfx_initUiTextureSlots(4);
    menu_resetItemAnimState();
    p = task_create(menu_headerTask, s_404648, 0, 0x34, 0)->work;
    p->f2 = 0;
    p->f4 = -0x40;
    p->f1 = 0;
}
