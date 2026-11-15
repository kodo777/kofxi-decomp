#include "symbols.h"
#include "challenge.h"

extern int g_9bda40;
extern unsigned char g_9e9730;
extern int g_1dde8e0;
#define G_SEL (*(volatile int *)&g_1dde8e8)
extern int FUN_001a3420(int, int, int);
extern void FUN_00301ae0(int, int);
extern void FUN_00301fd0(void);
extern void FUN_003059e0(void (*)(void));
extern signed char FUN_003365e0(int, int, signed char);
extern int FUN_00336a10(int, signed char);
extern void FUN_0014e3f0(int, int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_00307110(void);
extern void FUN_00333300(void);
extern void FUN_003542f0(void);
extern void FUN_003530f0(void);
extern char D_4035A0[];
extern char D_403598[];
extern void scene_MainMenu_B(void);

typedef struct { unsigned short x, y; char s[40]; } MenuEnt;
extern MenuEnt D_403430[6];

void FUN_003061f0(void)
{
    short i;
    short pad;
    MenuEnt *q, *p;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (FUN_001a3420(g_9e9730, 0, 8) != 0) {
        FUN_00301ae0(0, 9);
        FUN_00305940();
        return;
    }
    pad = FUN_001a3420(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (FUN_001a3420(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = FUN_003365e0(*(signed char *)&g_1dde8f0, 6, g_9e9730 + 1);
        }
        if (FUN_00336a10(0x2000, g_9e9730 + 1) != 0 && g_1dde8f0 == 0) {
            FUN_00305940();
        } else if (FUN_00336a10(0x4000, g_9e9730 + 1) != 0) {
            FUN_0014e3f0(0x13E, 0);
            FUN_00305940();
        } else if (FUN_00336a10(0x2000, g_9e9730 + 1) != 0) {
            FUN_0014e3f0(0x126, 0);
            switch (g_1dde8f0) {
            case 1:
                FUN_003059e0(FUN_00307110);
                break;
            case 2:
                g_1dde808 = 0;
                g_1dde818 = 0;
                FUN_003059e0(FUN_00333300);
                break;
            case 3:
                FUN_00301fd0();
                FUN_00301ae0(g_challenge.b00, 0xB);
                task_create(FUN_003530f0, D_4035A0, 0, 0, 0);
                g_1dde810 = 0;
                g_1dfbf28 = 0.95f;
                g_1dde818 = 1;
                return;
            case 4:
            case 5:
                g_1dde818 = 2;
                G_SEL = 0;
                break;
            }
        }
    } else if (g_1dde818 == 1) {
        if (g_1dde810 & 2) {
            if (FUN_00336a10(0x2000, g_9e9730 + 1) != 0 || FUN_00336a10(0x4000, g_9e9730 + 1) != 0) {
                FUN_00301fd0();
                FUN_00301ae0(0, 9);
                g_1dde818 = 0;
            }
        }
        return;
    } else {
        if (pad & 0xA0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (FUN_00336a10(0x2000, g_9e9730 + 1) != 0) {
            if (G_SEL == 1) {
                if (g_1dde8f0 == 4) {
                    FUN_0014e3f0(0x126, 0);
                    FUN_003059e0(FUN_003542f0);
                } else {
                    FUN_0014e3f0(0x126, 0);
                    FUN_003059e0(scene_MainMenu_B);
                }
            } else {
                FUN_0014e3f0(0x13E, 0);
                g_1dde818 = 0;
            }
        } else if (FUN_00336a10(0x4000, g_9e9730 + 1) != 0) {
            FUN_0014e3f0(0x13E, 0);
            g_1dde818 = 0;
        }
        FUN_00339e90(0xF8, 0x110, G_SEL);
    }
    q = D_403430;
    p = D_403430;
    for (i = 0; i < 6; i++, q++, p++) {
        g_1dde8e0 = g_1dde8f0 != i;
        FUN_003396f0(p->x, p->y, q->s, g_1dde8e0);
        if (g_1dde8f0 == i) {
            FUN_003396f0(p->x - 18, p->y, D_403598, 0);
        }
    }
}
