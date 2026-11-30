/* NON-MATCHING best attempt: best 98.6%: #pragma push/opt_propagation off/pop + 'r = call(); *s7 = r;' (s7 now stays in s7, call shape matches) + loop as 'i = 0; do { ... i++; } while (i < 2);' (the pragma alone adds a pre-test slti/beqz; do-while removes it) (95.1 -> 98.6). Left: s3/s4 swapped (target i&0xff in s4, s3 = &g_9bea10[i]; ours the reverse) and target has 2 extra nops around case 1 *s3=3 store (lines 87/91, unfilled delay slots). Tried without pragma: r=call;*s7=r (91.1), r=*s7=call (91.1), register int r (no change). Next: declaration order of i vs s3, i as int with (unsigned char) casts at calls, if/else form of case 1 */
#include "symbols.h"

extern int FUN_0011d3f0(int, int);
extern int FUN_0011d818(int, int, int, int);
extern int FUN_0011d950(int, int, int, int);
extern int FUN_0011d5e8(int, int, int, int);
extern int FUN_0011d558(int, int);
extern int FUN_0011dad0(int, int, char *);
extern int FUN_001a2570(unsigned char, int);
extern void FUN_001a3130(unsigned char);
extern void pad_updateVibration(void *);

extern char g_9be8c0[][0xA0];
extern char g_9be960[];
extern unsigned char g_9bea08[][4];
extern unsigned char g_9bea10[][4];
extern unsigned char g_9bea18[][4];
extern unsigned char g_9bea14;
extern unsigned short g_9bea26, g_9bea32;

/* FUN_001a21d0 0x1A21D0, 928 bytes */
#pragma push
#pragma opt_propagation off
void FUN_001a21d0(void)
{
    unsigned char i;
    i = 0;
    do {
        register int *s7 = &(&g_9bea38)[i];
        register unsigned char *s3 = g_9bea10[i];
        register unsigned char *s2 = g_9bea18[i];
        register unsigned char *s1 = g_9bea08[i];
        register unsigned char *s6 = g_9bea00[i];
        register char *s8 = g_9be8c0[i];
        register int r;
        int v;
        r = FUN_0011d3f0(i, 0);
        *s7 = r;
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
        i++;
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
    pad_updateVibration(g_9be8c0);
    pad_updateVibration(g_9be960);
}
#pragma pop
