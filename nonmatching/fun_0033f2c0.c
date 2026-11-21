/* NON-MATCHING best attempt: best 96.9%: fixed: FUN_00302ea0 takes 12 args (0,-16,-1,640,480,0,0,16,16,(u8)g_1dde7e8,0,0 as in fun_00340e10); all return; in outer switch -> break; (removed beql dead copies, 92.9->95.7); case 4 is if(!(g_1dde7d0++ & 3)) with inner cases ordered 1,0,7,8 (CW emits compares in reverse source order). Left: case 3 clamp, target reloads g_1ddea64 at the FUN_003019d0 join and uses v1 in the <0 branch, ours forwards a0 (bnezl+daddu a0,0 + dsll32/dsra32). Next lever: local t=g+g_1ddea6c; g=t; compare t; with g_1ddea64 volatile in symbols.h (check all users with make verify), or an inline helper for the 003019d0(3, g_9ed840+g*0x20400+0x691440) call */
#include "symbols.h"

extern int g_1ddea6c;
extern unsigned char g_3d3f08[];
extern char D_0105E880[];
void FUN_0032fcd0(void);
void FUN_003019d0(int a, void *b);
void FUN_0030d680(void);
void FUN_0032ff70(void *a, int b, signed char c, int d, int e, int f);
void FUN_0033e330(void *a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
void FUN_00341080(void);
void task_create(void *a, void *b, int c, int d, int e);

void FUN_0033f940(void);
void FUN_00340870(void);
void FUN_00340e10(void);
void FUN_0033e400(void);
extern char s_404f08[];
#define F940 ((void *)FUN_0033f940)

#define SEQ(x) \
    FUN_0033e330(F940, 1, 1, 608, 112, 64, 0, 1, x, 0); \
    FUN_0033e330(F940, 0, 2, 32, 208, 576, 3, 4, 5, 0); \
    FUN_0033e330(F940, 1, 3, 608, 304, 64, 6, 7, 8, 1)

/* FUN_0033f2c0 0x33F2C0, 1664 bytes */
void FUN_0033f2c0(void)
{
    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        FUN_003019d0(2, D_0105E880);
        FUN_003019d0(3, g_9ed840 + g_1ddea64 * 0x20400 + 0x691440);
        g_1dde808 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        FUN_0030d680();
        g_1dde818 += 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            switch (g_1dde7c8) {
            case 0:
                FUN_0032ff70(F940, 1, g_1dde7c8, 640, 80, 320);
                g_1dde7c8 += 1;
                break;
            case 1:
                SEQ(2);
                g_1dde7c8 += 6;
                break;
            case 7:
                FUN_0032ff70(F940, 0, 7, -288, 400, 64);
                g_1dde7c8 += 1;
                break;
            case 8:
                FUN_0032ff70(F940, 1, 8, 640, 400, 480);
                g_1dde7c8 += 1;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && g_1dde7c8 >= 9) {
            task_create((void *)FUN_00340870, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 += 1;
        }
        g_1dde7d0 += 1;
        break;
    case 2:
        if (g_1dde7d0 < 0x55) {
            g_1dde7d0 += 1;
            if (g_1dde7d0 == 0x55)
                FUN_0030d680();
        }
        break;
    case 3:
        if (g_1dde810 & 2) {
            g_1ddea64 += g_1ddea6c;
            if (g_1ddea64 < 0)
                g_1ddea64 = g_3d3f08[g_1ddea78] - 1;
            else if (g_1ddea64 >= g_3d3f08[g_1ddea78])
                g_1ddea64 = 0;
            FUN_003019d0(3, g_9ed840 + g_1ddea64 * 0x20400 + 0x691440);
            g_1ddea68 = 0;
            g_1dde810 = 0;
            g_1dde7d0 = 0;
            g_1dde7c8 = 0;
            g_1dde818 = 4;
        }
        break;
    case 4:
        if (!(g_1dde7d0++ & 3)) {
            switch (g_1dde7c8) {
            case 1:
                SEQ(2);
                g_1dde7c8 += 7;
                break;
            case 0:
            case 7:
            case 8:
                g_1dde7c8 += 1;
                break;
            }
        }
        if (g_1dde810 & 2) {
            task_create((void *)FUN_00340870, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 = 2;
        }
        break;
    case 9:
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && (g_1dde810 & 4)) {
            g_1ddea60 = 2;
            FUN_00156380((int)FUN_00340e10);
            g_1dde818 = 0;
            FUN_00302ea0(0, -16, -1, 640, 480, 0, 0, 16, 16, (unsigned char)g_1dde7e8, 0, 0);
            g_1dde820 = 0x12;
        }
        break;
    case 10:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_0033e400);
            g_1dde820 = 14;
            g_1dde818 = 0;
            g_1dde800 = 2;
            FUN_00341080();
        }
        break;
    }
}
