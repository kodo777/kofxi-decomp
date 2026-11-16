/* NON-MATCHING best attempt: best 98.1%: same size (1992). Left: li a0,3 hoisted before lbu f4F0 (ours lbu first); 'if (v>11) v=11; *s1=v' gives bnezl+sb in slot vs target bnez/nop/li/sb (x2); 342af0((unsigned char)s6) gives andi where target has move (drop the cast, s6 is uchar); g_menuCtx reg a4/a5 vs t0 and base-addr load order in the g_9bf242 index expression. Tried: s6 int->uchar (daddiu fixed), returns after each else-if block (restores dead copies, size equal), ushort params on 208c60/208bd0, int s0/old, !f1C, reversed ptr decl order. Next: remove cast, ternary clamp, reorder index terms. */
#include "symbols.h"
#include "menuctx.h"

extern unsigned short g_9bea26;
extern void FUN_002094c0(void);
extern void FUN_00208770(void);
extern unsigned short g_9bf242[];
extern unsigned int g_9eb7c8;
extern unsigned char D_3998A0[];

extern void FUN_002054b0(void);
extern void FUN_00205410(void);
extern void FUN_00203e40(int);
extern void FUN_002041d0(int);
extern void FUN_00205c80(int, int, int, int);
extern void FUN_00205d60(int, int);
extern void FUN_00208190(void);
extern void FUN_002081d0(void);
extern void FUN_00208150(void);
extern void FUN_00205750(int);
extern void FUN_002052e0(void);
extern void FUN_00205800(int, int);
extern void FUN_00205250(void);
extern void FUN_00205ea0(int, int);
extern void FUN_0014e3f0(int, int);
extern unsigned char FUN_00208c60(int, int,unsigned short, int *);
extern unsigned char FUN_00208bd0(int,unsigned char, unsigned short, int *);
extern int FUN_00342af0(int, int, int);
extern int FUN_00342b80(int, int, int);

/* FUN_00208cf0 0x208CF0, 2000 bytes */
void FUN_00208cf0(void)
{
    int fl;
    int i = g_9e9480;
    unsigned short s7 = *(unsigned short *)((char *)&g_9bea20 + i * 12);
    unsigned short s8 = *(unsigned short *)((char *)&g_9bea22 + i * 12);
    unsigned short s5 = *(unsigned short *)((char *)&g_9bea26 + i * 12);
    unsigned char *s4, *s3, *s2, *s1;
    unsigned char s6;
    int s0;
    int old;
    int a3;

    fl = 0;
    FUN_002054b0();
    if (g_menuCtx->f1C != 0) {
        s4 = &g_menuCtx->f66;
        s3 = &g_menuCtx->f67;
        s2 = &g_menuCtx->f64;
        s1 = &g_menuCtx->f65;
        s6 = 12;
    } else {
        s6 = g_menuCtx->f502;
        s4 = &g_menuCtx->f64;
        s3 = &g_menuCtx->f65;
        s2 = &g_menuCtx->f66;
        s1 = &g_menuCtx->f67;
    }
    old = *s3;
    s0 = *s4;
    if (g_menuCtx->f4F0 == 3) {
        if (!(g_menuCtx->f61 & 2)) {
            *s4 = FUN_00208c60(15, s0, s5, &fl);
        }
        if (!(g_menuCtx->f61 & 1)) {
            *s3 = FUN_00208bd0(s6, *s3, s5, &fl);
        }
    } else {
        if (!(g_menuCtx->f61 & 2)) {
            *s4 = FUN_00342b80(15, s0, (unsigned short)s5);
        }
        if (!(g_menuCtx->f61 & 1)) {
            *s3 = FUN_00342af0((unsigned char)s6, *s3, (unsigned short)s5);
        }
    }
    if ((s0 == 0 && *s4 == 14) || (s0 == 14 && *s4 == 0)) {
        fl |= 1;
    }
    if (g_menuCtx->f18 != 0) {
        s5 = (unsigned short)s5;
        if (FUN_00342af0(2, 0, s5) != 0) {
            FUN_00205410();
        }
        if (g_menuCtx->fC != 0 && FUN_00342b80(2, 0, s5) != 0 && g_menuCtx->f4F0 != 3) {
            *s2 = 0;
            *s4 = 0;
            if (g_menuCtx->f1C == 0 && g_menuCtx->f4F0 != 3) {
                int v = *s3;
                if (v > 11) {
                    v = 11;
                }
                *s1 = v;
            }
            FUN_00205410();
            FUN_00203e40(g_menuCtx->f504[g_menuCtx->f65]);
            g_menuCtx->f1C = !g_menuCtx->f1C;
            return;
        }
        if (fl & 1) {
            *s2 = *s4;
            *s4 = s0;
            if (g_menuCtx->f1C == 0) {
                int v = *s3;
                if (v > 11) {
                    v = 11;
                }
                *s1 = v;
            }
            g_menuCtx->f1C = !g_menuCtx->f1C;
            FUN_00205410();
            FUN_00203e40(g_menuCtx->f504[g_menuCtx->f65]);
        }
    }
    if (g_menuCtx->f1C == 0 && old != *s3) {
        FUN_00203e40(g_menuCtx->f504[g_menuCtx->f65]);
    }
    a3 = (unsigned short)s8;
    if (a3 & 0x8000) {
        if (g_menuCtx->f4F0 != 3) {
            FUN_002041d0(3);
            FUN_00205c80((unsigned char)g_menuCtx->f0, (unsigned char)g_menuCtx->f20, *s4, *s3);
        }
    } else {
        int a2 = (unsigned short)s7;
        if (a2 & 0x8000) {
            if (g_menuCtx->f4F0 == 3) {
                FUN_00205d60(*s4, *s3);
            }
        } else {
            if (g_menuCtx->f4F0 == 3 && (a2 ^ 0x8000) != 0) {
                FUN_00208190();
                return;
            }
            if ((a3 & 0x2000) && g_menuCtx->f4F1 != 0) {
                g_menuCtx->fC = 0;
                g_menuCtx->f6C = *(unsigned short *)((char *)g_9bf242 + (g_menuCtx->f5C << 10) + ((g_menuCtx->f64 + (g_menuCtx->f20 << 8) + (g_menuCtx->tbl[(g_menuCtx->f5C << 4) + g_menuCtx->f65] << 4)) << 1));
                FUN_002041d0(2);
                FUN_0014e3f0(0x126, 0);
                FUN_00156380((int)FUN_002094c0);
                g_menuCtx->f61 = 0;
                return;
            }
            if (a3 & 8) {
                if (g_menuCtx->f4F7 == 9) {
                    g_menuCtx->f18 = 1;
                    g_menuCtx->f4F7 = 11;
                    g_menuCtx->f4F1 = 0;
                    FUN_00205410();
                    return;
                }
                if (g_menuCtx->f18 != 0) {
                    FUN_002081d0();
                }
                return;
            } else if (a3 & 1) {
                if (g_menuCtx->f4F8 == 10) {
                    if (g_menuCtx->fC != 0) {
                        FUN_0014e3f0(0x126, 0);
                        FUN_00205750(g_menuCtx->f65);
                        FUN_002052e0();
                        return;
                    }
                    FUN_0014e3f0(0x126, 0);
                    FUN_00205800(g_menuCtx->f65, g_menuCtx->f64 + 1);
                    FUN_00205250();
                }
                return;
            } else {
                if (a3 & 0x4000) {
                    FUN_0014e3f0(0x13E, 0);
                    if (g_menuCtx->f14 != 0) {
                        FUN_00208150();
                    } else if (g_menuCtx->f18 != 0) {
                        FUN_002081d0();
                    } else {
                        FUN_002041d0(0);
                        FUN_00156380((int)FUN_00208770);
                        g_menuCtx->f61 = 0;
                        g_menuCtx->fC = 0;
                        g_menuCtx->f64 = 0;
                        g_menuCtx->f65 = 0;
                        FUN_00203e40(*(unsigned short *)(g_9eb7c8 + (D_3998A0[g_menuCtx->f0] << 5)));
                    }
                    return;
                }
                if (a3 & 0x800) {
                    if (g_menuCtx->f4F5 == 5) {
                        g_menuCtx->f61 |= 2;
                        g_menuCtx->f4F5 = 7;
                        g_menuCtx->fC = 1;
                    } else {
                        g_menuCtx->f61 ^= 2;
                        g_menuCtx->f4F5 = 5;
                        g_menuCtx->fC = 0;
                    }
                    return;
                }
                if (a3 & 0x400) {
                    if (g_menuCtx->f4F6 == 6) {
                        g_menuCtx->f14 = 1;
                        g_menuCtx->f4F1 = 0;
                        g_menuCtx->f4F6 = 7;
                    } else if (g_menuCtx->f14 != 0) {
                        FUN_00208150();
                    }
                } else if (a3 & 0x1000) {
                    FUN_00205ea0(g_menuCtx->f64, g_menuCtx->f65);
                }
            }
        }
    }
}
