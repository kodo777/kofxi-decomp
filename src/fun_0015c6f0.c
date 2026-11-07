#include "symbols.h"

extern void FUN_0015f0a0(void *a, void *b);
extern void FUN_00164a20(void *a);
extern void FUN_00164b80(void *a);
extern int (*g_opTbl_35e8d0[])(unsigned char *, void *);

/* FUN_0015c6f0 0x15C6F0, 208 bytes */
void FUN_0015c6f0(void *arg0)
{
    unsigned char *s1;
    char *s0;
    int r;
    s0 = *(char **)((char *)arg0 + 16);
    s1 = *(unsigned char **)(s0 + 0x5e8);
    FUN_0015f0a0(s0, arg0);
    while (1) {
        if (*s1 == 0xff) {
            if (*(int *)(s0 + 0xdc) & 0x73000) {
                FUN_00164b80(arg0);
            } else {
                FUN_00164a20(arg0);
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
