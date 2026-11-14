/* NON-MATCHING best attempt: best 85.9%: target hoists all 6 pointers (g_9bea38/10/18/08/00 via one a0=p*4, s8=&g_9be8c0[p]) into s7,s3,s2,s1,s6,s8 before the call; ours sinks the g_9bea38 store address and keeps off in s2, so frame 0x90 vs 0xa0 and reg numbering differ. Tried int i/p&0xFF, byte-offset pointers, r=*s7=call() */
#include "symbols.h"

extern int FUN_0011d3f0(int, int);
extern int FUN_0011d818(int, int, int, int);
extern int FUN_0011d950(int, int, int, int);
extern int FUN_0011d5e8(int, int, int, int);
extern int FUN_0011d558(int, int);
extern int FUN_0011dad0(int, int, char *);
extern int FUN_001a2570(int, int);
extern void FUN_001a3130(int);
extern void FUN_001a2f50(void *);

extern char g_9be8c0[];
extern char g_9be960[];
extern unsigned char g_9bea08[][4];
extern unsigned char g_9bea10[][4];
extern unsigned char g_9bea18[][4];
extern unsigned char g_9bea14;
extern unsigned short g_9bea26, g_9bea32;

/* FUN_001a21d0 0x1A21D0, 928 bytes */
void FUN_001a21d0(void)
{
    int i = 0;
    do {
        int p = i & 0xFF;
        int r;
        int v;
        int off = p * 4;
        int *s7 = (int *)((char *)&g_9bea38 + off);
        unsigned char *s3 = (unsigned char *)g_9bea10 + off;
        unsigned char *s2 = (unsigned char *)g_9bea18 + off;
        unsigned char *s1 = (unsigned char *)g_9bea08 + off;
        unsigned char *s6 = (unsigned char *)g_9bea00 + off;
        char *s8 = g_9be8c0 + p * 0xA0;
        r = *s7 = FUN_0011d3f0(p, 0);
        if (r == 0) {
            *s3 = 0;
            *s2 = 0;
            FUN_001a3130(i);
        }
        switch (*s3) {
        case 0:
            if (r == 6 || r == 2) {
                int w = FUN_0011d818(p, 0, 1, 0);
                if (w != 0) {
                    v = FUN_0011d818(p, 0, 2, 0);
                    if (v > 0) w = v;
                    *s1 = w;
                    *s6 = 0;
                    if (v == 7 || v == 4) {
                        if (FUN_0011d818(p, 0, 4, -1) != 0) {
                            if (FUN_0011d950(p, 0, 1, 3) != 1) break;
                            *s1 = 7;
                        }
                        *s3 = 1;
                    } else {
                        *s3 = 3;
                    }
                }
            }
            break;
        case 1:
            if (r == 6 || r == 2) {
                if (FUN_0011d5e8(p, 0, -1, 0) == 0) *s3 = 3;
                if (FUN_0011dad0(p, 0, s8 + 5) != 0) *s3 = 2;
            }
            break;
        case 2:
            if (r == 6 || r == 2) {
                if (FUN_0011d558(p, 0) == 1) *s3 = 1;
                if (FUN_0011d558(p, 0) == 0) {
                    *s3 = 3;
                    *s6 = 1;
                }
            }
            break;
        default:
            if (r == 6 || r == 2) {
                if (FUN_001a2570(i, 0) == 0) {
                    *s3 = 0;
                    *s2 = 0;
                } else {
                    *s2 = 1;
                }
            }
            break;
        }
        i = (i + 1) & 0xFF;
    } while (i < 2);
    if (g_9bea10[0][0] != 3) {
        g_9bea20 = 0;
        g_9bea22 = 0;
        g_9bea24 = 0;
        g_9bea26 = 0;
    }
    if (g_9bea14 != 3) {
        g_9bea2c = 0;
        g_9bea2e = 0;
        g_9bea30 = 0;
        g_9bea32 = 0;
    }
    FUN_001a2f50(g_9be8c0);
    FUN_001a2f50(g_9be960);
}
