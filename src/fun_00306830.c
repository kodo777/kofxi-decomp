#include "symbols.h"

extern int g_9bda40;
extern unsigned char g_9e9730;
extern unsigned char g_9bd9f8;
extern int g_1dde8e0;
extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00336a10(int, int);
extern signed char FUN_003365e0(int, int, int);
extern void FUN_00339fb0(void);
extern void FUN_003059e0(void *);
extern void scene_MainMenu_A(void);
extern void FUN_00307110(void);
extern void FUN_00333300(void);
extern void FUN_001a01e0(int);
extern char D_403598[];
#define G_SEL (*(volatile int *)&g_1dde8e8)

typedef struct {
    unsigned short x, y;
    char text[40];
} MenuEnt;
extern MenuEnt D_403350[];
extern MenuEnt D_403540[];

/* FUN_00306830 0x306830, 1120 bytes */
void FUN_00306830(void)
{
    short i;
    short pad;
    char *q;
    MenuEnt *p;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (FUN_001a3420(g_9e9730, 0, 8) != 0) {
        FUN_00305940();
        return;
    }
    for (i = 0, q = (char *)D_403350, p = D_403350; i < 5; i++, q += 44, p++) {
        g_1dde8e0 = (g_1dde8f0 != i);
        FUN_003396f0(p->x, p->y, q + 4, g_1dde8e0);
        if (g_1dde8f0 == i) {
            FUN_003396f0(p->x - 18, p->y, D_403598, 0);
        }
    }
    FUN_003396f0(D_403540[g_9e9730].x, D_403540[g_9e9730].y, D_403540[g_9e9730].text, 2);
    pad = FUN_001a3420(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (FUN_001a3420(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = FUN_003365e0((signed char)g_1dde8f0, 5, (signed char)(g_9e9730 + 1));
        }
        if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0 && g_1dde8f0 == 0) {
            FUN_00305940();
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            FUN_00305940();
        } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x126, 0);
            switch (g_1dde8f0) {
            case 1:
                G_SEL = 0;
                g_1dde818 = 1;
                break;
            case 2:
                FUN_003059e0(FUN_00307110);
                break;
            case 3:
                g_1dde808 = 0;
                g_1dde818 = 0;
                FUN_003059e0(FUN_00333300);
                break;
            case 4:
                g_1dde818 = 1;
                G_SEL = 0;
                break;
            }
        }
    } else {
        if ((short)pad & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            if (G_SEL == 1) {
                FUN_0014e3f0(0x126, 0);
                if (g_1dde8f0 == 1) {
                    FUN_00305940();
                    task_initPool();
                    slots_releaseAll();
                    FUN_001a01e0(0);
                    FUN_001a01e0(1);
                    g_9bd9f8 = 0;
                    FUN_00156380((int)scene_CharaSelect);
                } else {
                    FUN_003059e0(scene_MainMenu_A);
                }
            } else {
                FUN_0014e3f0(0x13e, 0);
                g_1dde818 = 0;
            }
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 0;
        }
        FUN_00339fb0();
    }
}
