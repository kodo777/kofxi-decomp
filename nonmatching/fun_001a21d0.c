/* NON-MATCHING best attempt: best 95.1%: unsigned char i (FUN_001a3130/1a2570 take unsigned char, others int -> andi s4 CSE), register pointer locals, if(v!=7&&v!=4){*s3=3}else.., case 3: default:, and '*s7 = call(); r = *s7;' fixed the hoist (85.4->95.1). Left: ours puts s7 ptr and r both in s0 (sw v0,0(s0); move s0,v0 after), target keeps s7 separate and stores s0 (move s0,v0; bnez; sw s0,0(s7)) -> one fewer saved reg, frame 0x90 vs 0xa0. Next: try 'r = call(); *s7 = r;' / s7 used again later in this shape */
#include "symbols.h"

extern int FUN_0011d3f0(int, int);
extern int FUN_0011d818(int, int, int, int);
extern int FUN_0011d950(int, int, int, int);
extern int FUN_0011d5e8(int, int, int, int);
extern int FUN_0011d558(int, int);
extern int FUN_0011dad0(int, int, char *);
extern int FUN_001a2570(unsigned char, int);
extern void FUN_001a3130(unsigned char);
extern void FUN_001a2f50(void *);

extern char g_9be8c0[][0xA0];
extern char g_9be960[];
extern unsigned char g_9bea08[][4];
extern unsigned char g_9bea10[][4];
extern unsigned char g_9bea18[][4];
extern unsigned char g_9bea14;
extern unsigned short g_9bea26, g_9bea32;

/* FUN_001a21d0 0x1A21D0, 928 bytes */
void FUN_001a21d0(void)
{
    unsigned char i;
    for (i = 0; i < 2; i++) {
        register int *s7 = &(&g_9bea38)[i];
        register unsigned char *s3 = g_9bea10[i];
        register unsigned char *s2 = g_9bea18[i];
        register unsigned char *s1 = g_9bea08[i];
        register unsigned char *s6 = g_9bea00[i];
        register char *s8 = g_9be8c0[i];
        int r;
        int v;
        *s7 = FUN_0011d3f0(i, 0);
        r = *s7;
        if (r == 0) {
            *s3 = 0;
            *s2 = 0;
            FUN_001a3130(i);
        }
        switch (*s3) {
        case 0:
            if (r == 6 || r == 2) {
                int w = FUN_0011d818(i, 0, 1, 0);
                if (w != 0) {
                    v = FUN_0011d818(i, 0, 2, 0);
                    if (v > 0) w = v;
                    *s1 = w;
                    *s6 = 0;
                    if (v != 7 && v != 4) {
                        *s3 = 3;
                    } else {
                        if (FUN_0011d818(i, 0, 4, -1) != 0) {
                            if (FUN_0011d950(i, 0, 1, 3) != 1) break;
                            *s1 = 7;
                        }
                        *s3 = 1;
                    }
                }
            }
            break;
        case 1:
            if (r == 6 || r == 2) {
                if (FUN_0011d5e8(i, 0, -1, 0) == 0) *s3 = 3;
                if (FUN_0011dad0(i, 0, s8 + 5) != 0) *s3 = 2;
            }
            break;
        case 2:
            if (r == 6 || r == 2) {
                if (FUN_0011d558(i, 0) == 1) *s3 = 1;
                if (FUN_0011d558(i, 0) == 0) {
                    *s3 = 3;
                    *s6 = 1;
                }
            }
            break;
        case 3:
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
    }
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
