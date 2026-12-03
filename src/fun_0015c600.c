#include "symbols.h"

extern void fx_stepFrame(void *a, void *b, void *c);
extern void fx_scriptUpdateActor(void *a, void *b);
extern void fx_deleteTask(void *a);
extern int (*g_opTbl_35e8d0[])(unsigned char *, void *);

/* fx_scriptTask 0x15C600, 240 bytes */
/* desc: Per-frame effect task that interprets the effect script opcodes and deletes itself at the end. */
void fx_scriptTask(void *arg0)
{
    unsigned char *s1;
    char *s0;
    int r;
    s0 = *(char **)((char *)arg0 + 16);
    s1 = *(unsigned char **)(s0 + 0x5e8);
    fx_stepFrame(s1, s0, arg0);
    while (1) {
        if (*s1 == 0xff || (*(unsigned short *)(s0 + 0x5e0) & 0x8000)) {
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
            fx_scriptUpdateActor(s1, s0);
            *(unsigned char **)(s0 + 0x5e8) = s1;
            return;
        }
    }
}
