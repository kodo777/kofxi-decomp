#include "symbols.h"

extern void menu_slideItemIn(char *p);
extern int menu_slideItemOut();

typedef struct { int pad[4]; char *p; } S330220;

/* desc: Per-item state step that waits for the exit delay, slides the item out and ends its task. */
void menu_updateItemExit(S330220 *a)
{
    char *p = a->p;
    switch (p[1]) {
    case 0:
        menu_slideItemIn(p);
        break;
    case 1:
        if (g_gameMode == 7) {
            if (g_1dde818 >= 9) p[1]++;
        } else {
            if (g_1dde818 >= 3) p[1]++;
        }
        break;
    case 2:
        if (menu_slideItemOut(p)) task_destroy(a);
        break;
    }
}
