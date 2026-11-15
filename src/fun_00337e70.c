#include "symbols.h"

typedef struct {
    char  a;
    char  b;
    short c;
    short d;
    char  pad6[6];
    int   e;
    char  pad10[4];
    int   g;
    int   h;
    int   i;
    char  pad20[12];
    int   j;
} TaskData;

typedef struct {
    char      pad[16];
    TaskData *data;
} Task;

extern char s_404b90[];
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0014d0e0(void);
extern void FUN_00301ae0(int, int);
extern void FUN_003059e0(void *);
extern void FUN_003302f0(void);
extern void FUN_00330330(void);
extern void FUN_00330970(void);
extern void FUN_00338b80(void);
extern void FUN_003383d0(void);
extern void FUN_0032fe70(void);
extern void FUN_00333300(void);
extern void FUN_0033c9c0(void);
extern void FUN_0033c510(void);
extern void FUN_00336ea0(void (*fn)(void), char v, char a, short b, int c, int d);
extern void FUN_00336f40(void (*fn)(void), char v, char a, short b, int c, int d);
extern int FUN_0033a220(void);
extern void FUN_0033a290(void);
extern void FUN_0033a510(void);
extern void FUN_0033cc90(int);

/* FUN_00337e70 0x337E70, 1376 bytes */
void FUN_00337e70(void)
{
    switch (g_1dde818) {
    case 0: {
        TaskData *t;
        FUN_0014d0e0();
        FUN_00301ae0(0, 3);
        FUN_003302f0();
        t = task_create(FUN_00330970, s_404b90, 0, 52, 0)->data;
        t->c = 0;
        t->d = -64;
        t->b = 0;
        FUN_00330330();
        g_1dde818++;
        break;
    }
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 26) {
            switch (g_1dde7c8) {
            case 0:
                FUN_00336ea0(FUN_00338b80, 1, 0, 640, 64, 416);
                g_1dde7c8++;
                break;
            case 1:
            case 3:
            case 5:
            case 7:
            case 9:
            case 11:
            case 13:
            case 15:
            case 17:
            case 19: {
                int y = (g_1dde7c8 - 1) / 2 * 24 + 96;
                FUN_00336ea0(FUN_00338b80, 0, g_1dde7c8, -288, y, 64);
                g_1dde7c8++;
                FUN_00336ea0(FUN_00338b80, 1, g_1dde7c8, 736, y, 512);
                g_1dde7c8++;
                break;
            }
            case 21:
            case 22:
            case 23:
                FUN_00336ea0(FUN_00338b80, 0, g_1dde7c8, -288, (g_1dde7c8 - 21) * 24 + 336, 64);
                g_1dde7c8++;
                break;
            case 24:
                FUN_00336ea0(FUN_00338b80, 1, 24, 640, 416, 416);
                g_1dde7c8++;
                break;
            case 25:
                FUN_00336f40(FUN_00338b80, 0, 25, -288, 304, 168);
                g_1dde7c8++;
                break;
            }
        }
        if (g_1dde7d0 > 43) {
            task_create(FUN_003383d0, s_404b90, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818++;
        }
        g_1dde7d0++;
        break;
    case 2:
        FUN_003302f0();
        break;
    case 3:
        if (FUN_0033a750()) {
            g_1dde7e8 = 0;
            task_create(FUN_0032fe70, s_404b90, 0, 0, 0);
            g_1dde818 = 8;
            g_1dde810 = 0;
        } else if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde810 = 0;
            if (FUN_0033a220())
                return;
        }
        break;
    case 4:
        if (g_1dde810 & 8) {
            FUN_0033a510();
            g_1dde818 = 0;
        }
        break;
    case 5:
        if (g_1dde810 & 8) {
            FUN_0033a290();
            g_1dde818 = 0;
        }
        break;
    case 6:
        if (g_1dde7d0++ > 30) {
            FUN_003059e0(FUN_00333300);
            FUN_003302f0();
            g_1dde818 = 0;
        }
        break;
    case 7:
        if (g_1dde7d0++ > 30) {
            task_create(FUN_0033c9c0, s_404b90, 0, 0, 0);
            FUN_003059e0(FUN_0033c510);
            FUN_003302f0();
            FUN_0033ba10();
            FUN_00301ae0(0, 7);
            FUN_0033cc90(10);
            g_1dde818 = 1;
        }
        break;
    case 8:
        if (g_1dde810 & 8) {
            FUN_0033a220();
        }
        break;
    case 9:
    case 10:
        break;
    }
}
