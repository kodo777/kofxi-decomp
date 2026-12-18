#include "symbols.h"

extern unsigned char g_415bc0[];
extern unsigned char g_415be1[];
extern char s_35c4f0[];
extern char s_35c518[];
extern char s_35c528[];
extern unsigned short s_35c530[];
void FUN_00127120(void *dst, void *src, int n);

/* FUN_0013b290 0x13B290, 208 bytes */
void FUN_0013b290(void)
{
    unsigned char *b = g_415bc0;
    unsigned int i;
    unsigned char *q;
    unsigned short *t;
    unsigned short m;

    FUN_00127120(b, s_35c4f0, 33);
    menu_shuffleBytes(b, 33);
    FUN_00127120(g_415be1, s_35c518, 12);
    i = 5;
    q = g_415be1;
    q += 5;
    t = s_35c530 + 5;
    m = g_9bec80;
    for (; i < 12; i++, q++, t++) {
        if (!(m & *t)) {
            *q = 0xFF;
        }
    }
    menu_shuffleBytes(b + 33, 12);
    FUN_00127120(b + 45, s_35c528, 2);
}
