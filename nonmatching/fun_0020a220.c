/* NON-MATCHING best attempt: best 98.2%: only missing 'move t0,v0' copy of FUN_0021ee90 result (ours compares v0 directly, 4 bytes smaller); tried register, temp copy, switch (79%). struct layout a[15]/b[9]/c[0xA4]/volatile d/e[0x20] matches stack */
#include "symbols.h"

extern int FUN_0021ee90(void);
extern void FUN_0021f018(char *);
extern void FUN_0021ef78(void);
extern void FUN_0021f2c8(char *);
extern void FUN_00209d70(int, int, char *);
extern void FUN_002099d0(void *);
extern void FUN_0020a330(void);
extern char s_3ef910[], s_3ef930[], s_3ef8c0[];
extern char g_1c0a040[], g_1c0a020[];
extern int g_3d4300;
extern char g_3d4200[];

/* FUN_0020a220 0x20A220, 272 bytes */
void FUN_0020a220(void)
{
    struct { char a[15]; char b[9]; char c[0xA4]; volatile int d; char e[0x20]; } s;
    int r = FUN_0021ee90();
    int t = r;
    if (t == 1) {
        FUN_0021f018(s.e);
        FUN_00209d70(11, *(int *)(s.e + 16), s.e);
        FUN_0021ef78();
    } else if (t == 50) {
        FUN_0021f2c8(s.a);
        FUN_00225f58(s_3ef910, 421, 5, s_3ef930, s.a, s.b, s.c, s.d);
        FUN_00129f70(g_3d4200, s.c);
        g_3d4300 = s.d;
        FUN_00129f70(g_1c0a040, s.a);
        FUN_00129f70(g_1c0a020, s.b);
        FUN_002099d0(FUN_0020a330);
    } else if (t != 0) {
        FUN_00225f58(s_3ef910, 434, 5, s_3ef8c0);
    }
}
