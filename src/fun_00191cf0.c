#include "symbols.h"

typedef struct { char pad[1]; unsigned char state; } St191cf0;
extern int director_isCtrlDone(int, int);
extern char s_3de8c0[];

/* hud_showSideMsgFlag40 0x191CF0, 16 bytes */
/* desc: Side message handler for event flag 0x40, called by hud_sideMessageTask like its sibling flag handlers. */
void hud_showSideMsgFlag40(void)
{
    director_createCtrlTask(0x4A, 1, 2);
}

/* FUN_00191d00 0x191D00 */
void FUN_00191d00(Task *t)
{
    St191cf0 *s = t->work;
    switch (s->state) {
    case 0:
        director_createCtrlTask(14, 1, 2);
        s->state = 1;
    case 1:
        if (director_isCtrlDone(14, 2)) {
            s->state = 2;
        }
        break;
    case 2:
        ((St191cf0 *)task_create(hud_roundWinnerTask, s_3de8c0, 57, 3, 0)->work)->state = 0;
        g_1d4d918 |= 8;
        task_destroy(t);
        break;
    }
}
