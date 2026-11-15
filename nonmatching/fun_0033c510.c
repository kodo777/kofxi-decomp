/* NON-MATCHING best attempt: best 98.8%: same size; inner switch(g_1dde8b8) cases 4-8 compare chain has v in a1/8 in a0 (target v in a0, 8 in a1, beql a0,v1 with move a0,v1), final block lui order for g_9e95c0/g_1dde818 swapped. Top-level switch needs cases written ascending (CW emits reversed); inner jump-table switch needs cases 4-8 grouped + default break; tried local v, local t=...->p. Not tried: if-chain+goto for 8/7 case, other temp orderings */
#include "symbols.h"
#include "practice.h"

extern int g_1dde8b8;
extern int g_1dde860;
extern int g_1dde864;
extern unsigned char g_9e9730;
extern unsigned char g_1dde880;
extern int g_3d2800[];
extern char s_404b90[];
extern short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_0014d0e0(void);
extern int FUN_00336a10(int, int);
extern signed char FUN_003365e0(int, int, int);
extern void FUN_00301ae0(int, int);
extern void FUN_003302f0(void);
extern void FUN_00330330(void);
extern void FUN_0033b4e0(void);
extern void FUN_00339a40(void);
extern void FUN_0033cc90(void);
extern void FUN_0033d070(void);
extern void FUN_0033d9b0(void);
extern void FUN_003059e0(void *);
extern void FUN_0033c9c0(void);
extern void FUN_00330970(void);
extern void FUN_00337e70(void);
extern void FUN_00307110(void);

typedef struct {
    char pad0;
    char b1;
    short h2;
    short h4;
} T33c;
typedef struct {
    char pad[0x10];
    T33c *p;
} Tk33c;
extern Tk33c *task_create(void *fn, char *name, int a, int b, int c);

#define G_SEL (*(int *)&g_1dde8e8)
#define G_CUR (*(int *)&g_1dde8f0)

/* FUN_0033c510 0x33C510, 1200 bytes */
void FUN_0033c510(void)
{
    switch (g_1dde818) {
    case 0:
        FUN_0014d0e0();
        FUN_0033b4e0();
        FUN_00301ae0(0, 7);
        FUN_003302f0();
        FUN_00330330();
        FUN_0033ba10();
        task_create(FUN_0033c9c0, s_404b90, 0, 0, 0);
        G_CUR = 0;
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!FUN_001a3420(g_9e9730, 1, 0x6000)) {
            G_CUR = FUN_003365e0((signed char)G_CUR, 9, (signed char)(g_9e9730 + 1));
        }
        if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde8b8 = 8;
            G_CUR = 8;
            G_SEL = 0;
            g_1dde818 = 2;
        } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x126, 0);
            g_1dde8b8 = g_3d2800[G_CUR];
            switch (g_1dde8b8) {
            case 0:
                g_1dde8c8 = 0;
                FUN_0033b4e0();
                FUN_0033ba10();
                g_1dde818 = 0;
                FUN_00305940();
                break;
            case 1:
                g_1dde8c8 = 0;
                FUN_0033b4e0();
                FUN_0033ba10();
                g_1dde818 = 0;
                FUN_00305940();
                break;
            case 3:
                g_1dde860 = 1;
                g_1dde864 = 1;
                g_1dde818 = 3;
                break;
            case 2:
                FUN_003059e0(FUN_00307110);
                g_1dde818 = 0;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                g_1dde818 = 2;
                break;
            default:
                break;
            }
            G_SEL = 0;
        }
        break;
    case 2:
        if (FUN_001a3420(g_9e9730, 0, 0) & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = !G_SEL;
        } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) && g_1dde818 == 2) {
            FUN_0014e3f0(0x126, 0);
            if (G_SEL == 1) {
                int v = g_1dde8b8;
                switch (v) {
                case 4:
                case 5:
                case 6:
                    FUN_0033cc90();
                    g_1dde818 = 1;
                    break;
                case 7:
                    FUN_0033cc90();
                case 8: {
                    T33c *t;
                    g_9bd590 = 0;
                    FUN_00339a40();
                    FUN_003059e0(FUN_00337e70);
                    g_9e95c0 = 9;
                    g_practice.o0 = g_1dde880;
                    FUN_00301ae0(0, 3);
                    FUN_003302f0();
                    t = task_create(FUN_00330970, s_404b90, 0, 0x34, 0)->p;
                    t->h2 = 0;
                    t->h4 = -64;
                    t->b1 = 0;
                    g_1dde818 = 1;
                    g_9e95c0 = 0;
                    break;
                }
                }
            } else {
                g_1dde818 = 1;
            }
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 1;
        }
        break;
    case 3:
        FUN_0033d070();
        break;
    case 4:
        FUN_0033d9b0();
        break;
    case 9:
        break;
    }
}
