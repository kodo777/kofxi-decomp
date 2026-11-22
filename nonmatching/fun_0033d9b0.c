/* NON-MATCHING best attempt: best 96.4%: accumulate into global g_1dde8a0 |= g_3d33b8[t] with function-scope unsigned char t = utbl[i] (fixes andi 0xff/0xffff, 91.7->96.4) and unsigned short s0; remaining: loop regs r8/r9 vs target t0/t1, memmove arg order (size computed before g+1, extra andi v1), tail join b/nop + bnel to epilogue. Tried: inline (u16) diff instead of local r (same), else-if instead of return in 0x4000 branch (same), early return in inner if (95.8, worse) */
#include "symbols.h"

extern unsigned char g_9e9730;
extern int g_1dde8c0;
extern unsigned short g_1dde8a0;
extern unsigned short g_3d33d0[];
extern int g_1dde8b0;
extern unsigned char g_1dde888;
extern int FUN_001a3420(int, int, int);
extern int FUN_003366d0(int, int, int);
extern int FUN_003365e0(int, int, int);
extern int FUN_00336a10(int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_001271d0(void *, void *, int);

#define tbl ((signed char *)&g_1dde890)
#define utbl ((unsigned char *)&g_1dde890)

typedef struct List33d9b0 {
    short pad0;
    unsigned short count;
    unsigned short v[1];
} List33d9b0;

/* FUN_0033d9b0 0x33D9B0, 1008 bytes */
void FUN_0033d9b0(void)
{
    List33d9b0 *e = (List33d9b0 *)(&g_9e8b10 + g_9e9730 * 0x4B4);
    unsigned short s0 = FUN_001a3420(g_9e9730, 2, 0);
    unsigned short i;
    unsigned short r;
    unsigned char t;

    g_1dde8c0 = (signed char)FUN_003366d0((signed char)g_1dde8c0, 6, (signed char)(g_9e9730 + 1));
    if (s0 & 0x50) {
        FUN_0014e3f0(0x125, 0);
        if (g_1dde8c0 == 0) {
            tbl[g_1dde8c0] = FUN_003365e0(tbl[g_1dde8c0], 9, (signed char)(g_9e9730 + 1));
        } else {
            tbl[g_1dde8c0] = FUN_003365e0(tbl[g_1dde8c0], 7, (signed char)(g_9e9730 + 1));
        }
        goto common;
    }
    if (FUN_00336a10(0xa000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(0x126, 0);
        g_1dde888 = 0;
        g_1dde818 = 3;
        g_1dde8a0 = g_3d33d0[g_1dde890];
        for (i = 1; i < 7; i++) {
            if ((t = utbl[i]) != 0) {
                g_1dde8a0 |= g_3d33b8[t];
            }
        }
        if (g_1dde8b0 == 0) {
            if (e->count < 599) {
                e->count++;
            }
            if ((unsigned short)(e->count - g_1dde8c8) != 0) {
                List33d9b0 *p = (List33d9b0 *)(&g_9e8b10 + g_9e9730 * 0x4B4);
                FUN_001271d0(&p->v[g_1dde8c8 + 1], &p->v[g_1dde8c8], (unsigned short)(e->count - g_1dde8c8) * 2);
            }
            e->v[g_1dde8c8] = g_1dde8a0;
            if (g_1dde8c8 < 599) {
                g_1dde8c8++;
                if (g_1dde8c8 < 599 && g_1dde8c8 == e->count) {
                    e->v[g_1dde8c8] = 0;
                }
            }
        } else {
            e->v[g_1dde8c8] = g_1dde8a0;
            if (e->count < 599 && g_1dde8c8 == e->count) {
                e->count++;
                e->v[e->count] = 0;
            }
        }
    } else {
        if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde888 = 0;
            g_1dde818 = 3;
        } else {
common:
        g_1dde8a0 = g_3d33d0[g_1dde890];
        for (i = 1; i < 7; i++) {
            if ((t = utbl[i]) != 0) {
                g_1dde8a0 |= g_3d33b8[t];
            }
        }
        }
    }
}
