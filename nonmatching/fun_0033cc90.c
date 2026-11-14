/* NON-MATCHING best attempt: best 82.9%: prologue/jump table match; register allocation (e,m,s,so in s3,s0,s2,s1) and g_1d509c0 address CSE'd into s0 across the two FUN_001a3db0 calls (target rematerialises it), loop index regs. Tried ternary vs if(s) p+=0xE612, int vs uchar m, local decl order */
#include "symbols.h"
#include "../include/scene.h"

extern unsigned char g_9e9730;
extern unsigned char g_9e9740;
extern unsigned char g_9e95c0;
extern char g_9cb290[];
extern int g_1dde8b0;
extern char g_9e8b11, g_9e8b12, g_9e8b14, g_9e8af2, g_9e8af4;
extern char s_404e70[], s_404e80[];
extern void FUN_0033cfc0(void);
extern void FUN_00127120(void *dst, void *src, int n);

/* FUN_0033cc90 0x33CC90, 816 bytes */
void FUN_0033cc90(int a)
{
    int m;
    int s;
    char *e;
    unsigned short *d;
    char *f;
    e = &g_9e8b10 + g_9e9730 * 1204;
    s = g_9e9730 != 0;
    m = g_sides[s].member[g_sides[s].b03].m01;
    *(&g_9e8b11 + s * 1204) = m;
    switch (a) {
    case 4:
        g_1dde8c8 = 0;
        if (*(unsigned short *)(e + 2) > 0) {
            do {
                unsigned short x = *(unsigned short *)(&g_9e8b10 + g_9e9730 * 1204 + g_1dde8c8 * 2 + 4);
                if (x != 0) {
                    if (x == *(unsigned short *)(&g_9e8b10 + g_9e9730 * 1204 + g_1dde8c8 * 2 + 6)) {
                        FUN_0033cfc0();
                    } else {
                        g_1dde8c8++;
                    }
                } else {
                    g_1dde8c8++;
                }
            } while (g_1dde8c8 < *(unsigned short *)(e + 2));
        }
        g_1dde8c8 = 0;
        break;
    case 5:
        *(unsigned short *)(&g_9e8b12 + s * 1204) = 0;
        *(unsigned short *)(&g_9e8b14 + s * 1204) = 0;
        g_1dde8c8 = 0;
        break;
    case 6:
        g_1dde8c8 = 0;
        FUN_001a3db0(s_404e70, (int)g_1d509c0);
        FUN_00127120(g_9cb290 + s * 0xE612 + m * 1202,
                     (s ? (char *)g_1d509c0 + 0xE612 : (char *)g_1d509c0) + m * 1202, 1202);
        FUN_001a3db0(s_404e80, (int)g_1d509c0);
        goto L10;
    case 8:
    case 9:
        break;
    case 7:
        d = (unsigned short *)(g_9cb290 + s * 0xE612 + m * 1202);
        d[0] = *(unsigned short *)(&g_9e8b12 + s * 1204);
        FUN_00127120(d + 1, &g_9e8b10 + s * 1204 + 4, 1200);
        break;
    case 10:
    L10:
        g_9e95c0 = 9;
        FUN_0033ba10();
        f = &g_9e8b10 + s * 1204;
        d = (unsigned short *)(g_9cb290 + s * 0xE612 + m * 1202);
        FUN_00127120(f + 4, d + 1, 1200);
        *(unsigned short *)(&g_9e8b12 + s * 1204) = d[0];
        *f = 0;
        *(&g_9e8af0 + s * 12) = 0;
        *(unsigned short *)(&g_9e8af2 + s * 12) = 0;
        *(unsigned short **)(&g_9e8af4 + s * 12) = d;
        g_1dde8c8 = 0;
        g_1dde8b0 = 0;
        break;
    }
    g_9e9740 = 1;
}
