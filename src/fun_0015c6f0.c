#include "symbols.h"

extern void actor_updateAnimFreeze(void *a, void *b);
extern void fx_deleteTask(void *a);
extern int (*g_opTbl_35e8d0[])(unsigned char *, void *);

/* fx_scriptSimpleTask 0x15C6F0, 208 bytes */
/* desc: task running the bytecode through g_opTbl_35e8d0 until 0xff or yield, without the per-frame hooks of fx_scriptTask */
void fx_scriptSimpleTask(void *arg0)
{
    unsigned char *s1;
    char *s0;
    int r;
    s0 = *(char **)((char *)arg0 + 16);
    s1 = *(unsigned char **)(s0 + 0x5e8);
    actor_updateAnimFreeze(s0, arg0);
    while (1) {
        if (*s1 == 0xff) {
            if (*(int *)(s0 + 0xdc) & 0x73000) {
                fx_deleteTask(arg0);
            } else {
                bullet_deleteObjectTask(arg0);
            }
            return;
        }
        r = g_opTbl_35e8d0[*s1](s1 + 1, s0) & 0xff;
        s1 += r & ~0x80;
        if (r & 0x80) {
            *(unsigned char **)(s0 + 0x5e8) = s1;
            return;
        }
    }
}
