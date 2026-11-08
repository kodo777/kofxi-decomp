#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int a, b, c, d; } Ev;

extern Ev g_1da29d0;
extern Ev g_1da29c0;
extern int g_1da29d4;
extern int g_1da29d8;
extern int g_1da29dc;
extern int FUN_00273e90(Ev *p);
extern int FUN_00127088(Ev *a, Ev *b, int n);
extern void FUN_00127120(Ev *a, Ev *b, int n);
extern void FUN_0010f948(char *fmt, ...);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003125a0(void);
extern void FUN_003125d0(int a, int b);
extern int FUN_00343100(void);
extern char s_403780[];

/* FUN_00312490 0x312490, 272 bytes */
void FUN_00312490(void)
{
    g_1da29dc = 0;
    if (FUN_00273e90(&g_1da29d0) != 0) {
        ((Unal *)0)->v = 1;
    }
    if (FUN_00127088(&g_1da29c0, &g_1da29d0, 16) != 0) {
        FUN_0010f948(s_403780, g_1da29d0.a, g_1da29d4, g_1da29d8);
        FUN_00127120(&g_1da29c0, &g_1da29d0, 16);
    }
    switch (g_1da29d0.a) {
    case 5:
        FUN_002099d0(FUN_003125a0);
        break;
    case 6:
    case 7:
        FUN_003125d0(10, g_1da29d4);
        break;
    }
    if (FUN_00343100() < 0) {
        FUN_003125d0(16, 0);
    }
}
