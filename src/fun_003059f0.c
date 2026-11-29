#include "symbols.h"
extern void FUN_00301ae0(int, int);
extern int g_9bda40;
extern unsigned char g_9e9730;
extern unsigned char g_9bd9f8;
extern int g_1dde8e0;
extern char D_403598[];
#define G_SEL (*(volatile int *)&g_1dde8e8)
typedef struct {
    unsigned short x, y;
    char text[40];
} MenuEnt;
extern MenuEnt D_403350[];
extern MenuEnt D_4032A0[];
extern MenuEnt D_403540[];
#include "challenge.h"
extern char D_4035A0[];
extern MenuEnt D_403430[6];
extern char FUN_00354360[];
extern char D_4035A8[];
extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern signed char FUN_003365e0(int, int, int);
extern void FUN_003059e0(void *);
extern void file_invalidateLoadCache(void);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
void FUN_003059f0(void);
void FUN_00305a00(void);
void FUN_00305df0(void);
void FUN_003061f0(void);
void FUN_003066e0(void);
void FUN_00306830(void);

/* FUN_003059f0 0x3059F0, 16 bytes */
void FUN_003059f0(void)
{
    ((void (*)(void))g_1d11d40)();
}

/* FUN_00305a00 0x305A00 */
void FUN_00305a00(void)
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
                FUN_00305940();
                task_initPool();
                slots_releaseAll();
                side_resetRecord(0);
                side_resetRecord(1);
                g_9bd9f8 = 0;
                scene_setCurrent((int)scene_CharaSelect);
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
            FUN_0014e3f0(0x126, 0);
            if (G_SEL == 1) {
                FUN_003059e0(FUN_00306e50);
            } else {
                g_1dde818 = 0;
            }
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 0;
        }
        FUN_00339fb0();
    }
}
/* FUN_00305df0 0x305DF0, 1024 bytes */
void FUN_00305df0(void)
{
    short i;
    short pad;
    char *q;
    MenuEnt *p;
    MenuEnt *r;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (FUN_001a3420(g_9e9730, 0, 8) != 0) {
        FUN_00305940();
        return;
    }
    for (i = 0, q = (char *)D_4032A0, p = D_4032A0, r = D_403350; i < 4; i++, q += 44, p++, r++) {
        g_1dde8e0 = (g_1dde8f0 != i);
        FUN_003396f0(p->x, p->y, q + 4, g_1dde8e0);
        if (g_1dde8f0 == i) {
            FUN_003396f0(r->x - 18, r->y, D_403598, 0);
        }
    }
    FUN_003396f0(D_403540[g_9e9730].x, D_403540[g_9e9730].y, D_403540[g_9e9730].text, 2);
    pad = FUN_001a3420(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (FUN_001a3420(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = FUN_003365e0((signed char)g_1dde8f0, 4, (signed char)(g_9e9730 + 1));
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
                FUN_003059e0(FUN_00307110);
                break;
            case 2:
                g_1dde808 = 0;
                g_1dde818 = 0;
                FUN_003059e0(FUN_00333300);
                break;
            case 3:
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
                FUN_003059e0(scene_MainMenu_A);
            } else {
                FUN_0014e3f0(0x13e, 0);
                g_1dde818 = 0;
            }
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 0;
        }
        FUN_00339fd0();
    }
}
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
            g_1dde8f0 = FUN_003365e0(*(signed char *)&g_1dde8f0, 6, (signed char)(g_9e9730 + 1));
        }
        if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0 && g_1dde8f0 == 0) {
            FUN_00305940();
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            FUN_00305940();
        } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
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
                file_invalidateLoadCache();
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
            if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0 || FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
                file_invalidateLoadCache();
                FUN_00301ae0(0, 9);
                g_1dde818 = 0;
            }
        }
        return;
    } else {
        if (pad & 0xA0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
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
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            g_1dde818 = 0;
        }
        FUN_00339e90(0xF8, 0x110, G_SEL);
    }
    q = D_403430;
    p = D_403430;
    for (i = 0; i < 6; i++, q++, p++) {
        g_1dde8e0 = g_1dde8f0 != i;
        FUN_003396f0(p->x, p->y, q->text, g_1dde8e0);
        if (g_1dde8f0 == i) {
            FUN_003396f0(p->x - 18, p->y, D_403598, 0);
        }
    }
}
/* FUN_003066e0 0x3066E0, 336 bytes */
void FUN_003066e0(void)
{
    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if ((short)FUN_001a3420(g_9e9730, 0, 0) & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = (G_SEL != 0) ^ 1;
    } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
        FUN_0014e3f0(0x126, 0);
        if (G_SEL == 1) {
            FUN_003059e0(FUN_00354360);
        } else {
            FUN_003059e0(scene_MainMenu_B);
        }
    }
    FUN_00302ea0(-96, -96, -2, 768, 576, 0, 0, 32, 32, 255, 0, 1);
    FUN_003397f0(320, 164, D_4035A8, 0);
    FUN_00339f20(320, 200, G_SEL);
}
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
                    scene_setCurrent((int)scene_CharaSelect);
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
