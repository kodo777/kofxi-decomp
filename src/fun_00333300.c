#include "symbols.h"

typedef struct { unsigned short a, b, c; char pad[6]; } PEnt;

extern int g_1dde7f0[];
extern int g_1dde7f4;
#define g_9bea20x ((PEnt *)&g_9bea20)
extern unsigned char g_9cb250[];
extern void FUN_00301ae0(int, int);
extern void FUN_003302f0(void);
extern void FUN_00332f20(void);
extern void FUN_00333180(void);
extern void FUN_00337e70(void);
extern void FUN_00306c90(void);
extern void FUN_00339930(void);
extern void FUN_003059e0(void (*)(void));
extern void FUN_00336ea0(void (*)(void), int, int, int, int, int);
extern void FUN_00336f40(void (*)(void), int, int, int, int, int);
extern signed char FUN_003365e0(int, int, signed char);
extern signed char FUN_003366d0(signed char, int, signed char);
extern int FUN_00336a10(int, signed char);
extern void FUN_0014e3f0(int, int);
extern void FUN_001a2e20(int);
extern void FUN_001a30f0(int, int);
extern void FUN_001a3180(void);
extern int *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern char s_404650[];

/* FUN_00333300 0x333300, 1584 bytes */
void FUN_00333300(void)
{
    unsigned short i;
    unsigned short j;
    int c;
    int t;
    unsigned char *p;
    unsigned short pad;
    int *r;

    switch (g_1dde818) {
    case 0:
        if (g_gameMode != 8) {
            FUN_00301ae0(0, 5);
        } else {
            FUN_00301ae0(0, 4);
        }
        g_1dde7f4 = 0;
        g_1dde7f0[0] = 0;
        FUN_003302f0();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 13) {
            i = 0;
            do {
                c = g_1dde7c8;
                switch (c) {
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10:
                    if (i == 0) {
                        FUN_00336ea0(FUN_00332f20, i, c, -192, (c - 1) * 32 + 80, 96);
                    } else {
                        FUN_00336ea0(FUN_00332f20, i, c, 640, (c - 1) * 32 + 80, 352);
                        g_1dde7c8++;
                    }
                    break;
                }
                i++;
            } while (i < 2);
            switch (g_1dde7c8) {
            case 0:
                FUN_00336ea0(FUN_00332f20, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 11:
                FUN_00336f40(FUN_00332f20, 0, 11, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 12:
                FUN_00336ea0(FUN_00332f20, 1, 12, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if (g_1dde7d0 > 50) {
            i = 0;
            g_1dde818++;
            g_1dde810 = 0;
            do {
                r = task_create(FUN_00333180, s_404650, 0, 52, 0);
                *(int *)(((char **)r)[4] + 28) = i;
                i++;
            } while (i < 2);
        }
        g_1dde7d0++;
        break;
    case 2:
        i = 0;
        do {
            j = i;
            pad = g_9bea20x[j].b;
            g_1dde7f0[j] = FUN_003365e0(*(signed char *)&g_1dde7f0[j], 10, j + 1);
            if (pad & 1) {
                FUN_0014e3f0(294, 0);
                FUN_001a2e20((unsigned char)i);
            } else if (g_1dde7f0[j] < 8) {
                p = g_9cb250 + j * 9;
                p[g_1dde7f0[j]] = FUN_003366d0(p[g_1dde7f0[j]], 13, j + 1);
            } else if (g_1dde7f0[j] == 8) {
                if (pad & 0xa0) {
                    p = g_9cb250 + j * 9 + 8;
                    *p = FUN_003366d0(*p, 2, j + 1);
                    if (*p) {
                        FUN_001a30f0((unsigned char)i, 20);
                    }
                } else if (pad & 0x2000) {
                    FUN_0014e3f0(293, 0);
                    p = g_9cb250 + j * 9;
                    p[8] ^= 1;
                    if (p[8]) {
                        FUN_001a30f0((unsigned char)i, 20);
                    }
                }
            }
            if ((FUN_00336a10(0x2000, j + 1) && g_1dde7f0[j] == 9) || FUN_00336a10(0x4000, j + 1)) {
                if (FUN_00336a10(0x2000, j + 1) && g_1dde7f0[j] == 9) {
                    FUN_0014e3f0(294, 0);
                } else {
                    FUN_0014e3f0(318, 0);
                }
                FUN_001a3180();
                FUN_003302f0();
                g_1dde818 = 9;
            }
            i++;
        } while (i < 2);
        break;
    case 9:
        if (g_1dde7d0++ > 30) {
            FUN_003302f0();
            g_1dde800 = 2;
            g_1dde7f8 = 0;
            g_1dde818 = 1;
            if (g_gameMode == 8) {
                FUN_00339930();
                FUN_003059e0(FUN_00337e70);
                FUN_00301ae0(0, 3);
                FUN_003302f0();
                g_1dde810 |= 1;
                g_1dde818 = 1;
            } else {
                FUN_003059e0(FUN_00306c90);
                g_1dde810 |= 1;
            }
        }
        break;
    }
}
