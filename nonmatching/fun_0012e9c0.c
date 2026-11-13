/* NON-MATCHING best attempt: best 92.7%: only the second fill loop differs (still unrolled with for; first loop as do-while{p[0];i+=8;...} matched). Next: convert second loop to the same do-while form. Params int a,b,c,d; unsigned char ia=a; last index uses (a&0xff) */
#include "symbols.h"

extern char g_4121f0[];
extern char D_9BF240[];
extern char D_9E7EE0[];
extern void *FUN_0019f680(void *p, char *v, int n);

/* FUN_0012e9c0 0x12E9C0, 624 bytes */
void FUN_0012e9c0(int src, int a, int b, int c, int d)
{
    int i, j;
    short *p;
    char *q;
    unsigned char ia = a;

    q = g_4121f0 + (ia << 9);
    if ((unsigned char)c < 12) {
        FUN_0019f680(q, (char *)src + ((unsigned char)c << 9), 256);
    } else if (g_gameMode == 13) {
        if (g_9e9490 == 0) {
            if ((unsigned char)a < 3) {
                FUN_0019f680(q, D_9BF240 + ((unsigned char)b << 10) + (((unsigned char)c - 12) << 9), 256);
            } else {
                FUN_0019f680(q, D_9E7EE0 + (((unsigned char)a - 3) << 10), 256);
            }
        } else {
            if ((unsigned char)a < 3) {
                FUN_0019f680(q, D_9E7EE0 + ((unsigned char)a << 10), 256);
            } else {
                FUN_0019f680(q, D_9BF240 + ((unsigned char)b << 10) + (((unsigned char)c - 12) << 9), 256);
            }
        }
    } else {
        FUN_0019f680(q, D_9BF240 + ((unsigned char)b << 10) + (((unsigned char)c - 12) << 9), 256);
    }
    p = (short *)q;
    i = 0;
    do {
        p[0] = 0x3DEF;
        i += 8;
        p[16] = 0x3DEF;
        p[32] = 0x3DEF;
        p[48] = 0x3DEF;
        p[64] = 0x3DEF;
        p[80] = 0x3DEF;
        p[96] = 0x3DEF;
        p[112] = 0x3DEF;
        p += 128;
    } while (i < 16);
    q = g_4121f0 + ((ia << 8) + 0xC00) * 2;
    if ((unsigned char)d < 12) {
        FUN_0019f680(q, (char *)src + ((unsigned char)d << 9), 256);
    } else {
        FUN_0019f680(q, D_9BF240 + ((a & 0xff) << 10) + (((unsigned char)d - 12) << 9), 256);
    }
    p = (short *)q;
    for (j = 0; j < 16; j += 8) {
        p[0] = 0x3DEF;
        p[16] = 0x3DEF;
        p[32] = 0x3DEF;
        p[48] = 0x3DEF;
        p[64] = 0x3DEF;
        p[80] = 0x3DEF;
        p[96] = 0x3DEF;
        p[112] = 0x3DEF;
        p += 128;
    }
}
