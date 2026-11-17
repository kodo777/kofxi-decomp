/* NON-MATCHING best attempt: best 98.3% (attempt 2; case 0 store order 818++ then bf18=0 fixed in attempt 3 and kept). Remaining: case 9 CSEs FUN_003303d0 address into s0 across the two FUN_00156380 calls (target rematerializes lui/addiu each time); case 4 48-byte fill loop: target i=a2,p=a1,sext a0 and first compare into v0 (slti v0,a0,33) vs ours at; ternary form made it worse (95.6%). Tried: store reordering, (x!=0)^1 for sltu/xori, b00=g_1dde808 first. Function is named s_352240 in calib (referenced by fun_00331460/fun_003540b0). challenge.h gained b2d[3] (0xEFD) and h40/h42 (0xF10/0xF12). */
#include "symbols.h"
#include "challenge.h"

extern char s_405580[];
extern unsigned char g_1dfbf18;
extern signed char g_3d9810[][2];
extern void (*g_3d9870[])(void);
extern void (*g_1dfbf20)(void);
extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(void (*fn)(void), int a, signed char b, int c, int d, int e);
extern void FUN_00330010(void (*fn)(void), int a, signed char b, int c, int d, int e);
extern int FUN_00336520(signed char a, int b);
extern int FUN_003367c0(signed char a, int b);
extern int FUN_001a3420(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_00301ae0(int, int);
extern void FUN_00353470(void);
extern int FUN_0033de90(void);
extern void FUN_00331460(unsigned char p);
extern void FUN_0030d630(void);
extern void FUN_00352b30(void);
extern void FUN_00352dc0(void);
extern void FUN_00352f40(void);
extern void FUN_0032fe70(void);
extern void FUN_003303d0(void);

/* FUN_00352240 0x352240, 2288 bytes */
void s_352240(void)
{
    short s0, s1;
    short i;
    unsigned char *p;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_challenge.b00;
        g_1dde800 = g_1dde808 % 10;
        g_1dde7f8 = g_1dde808 / 10;
        g_1dde818++;
        g_1dfbf18 = 0;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 6) {
            switch (g_1dde7c8) {
            case 0:
            case 2:
                FUN_0032ff70(FUN_00352b30, 0, g_1dde7c8, -640, g_1dde7c8 * 64 + 128, 80);
                g_1dde7c8++;
                break;
            case 1:
                FUN_0032ff70(FUN_00352b30, 1, g_1dde7c8, 640, g_1dde7c8 * 64 + 128, 96);
                g_1dde7c8++;
                break;
            case 3:
                FUN_00330010(FUN_00352b30, 1, g_1dde7c8, 640, g_1dde7c8 * 64 + 128, 96);
                g_1dde7c8++;
                break;
            case 4:
                FUN_0032ff70(FUN_00352b30, 0, 4, -288, 400, 96);
                g_1dde7c8++;
            case 5:
                FUN_0032ff70(FUN_00352b30, 1, 5, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        g_1dde7d0++;
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            FUN_00352210();
            task_create(FUN_00352dc0, s_405580, 0, 0, 0);
        }
        break;
    case 2:
        s0 = FUN_001a3420(2, 0, 0);
        s1 = g_1dde800;
        if (g_1dde7f8 < 4)
            g_1dde800 = (signed char)FUN_003367c0(g_1dde800, 10);
        if (s1 == g_1dde800)
            g_1dde7f8 = (signed char)FUN_00336520(g_1dde7f8, 5);
        g_1dde808 = g_1dde800 + g_1dde7f8 * 10;
        if (((s0 & 0x2000) && g_1dde808 >= 40) || (s0 & 0x4000)) {
            if (s0 & 0x2000)
                FUN_0014e3f0(294, 0);
            else
                FUN_0014e3f0(318, 0);
            g_1dde818 = 9;
            g_1dde810 = 0;
        } else if (s0 & 0x2000) {
            FUN_0014e3f0(294, 0);
            FUN_00301ae0(g_1dde808, 10);
            task_create(FUN_00352f40, s_405580, 0, 0, 0);
            g_1dfbf28 = 0.95f;
            g_1dde818 = 3;
        }
        break;
    case 3:
        s0 = FUN_001a3420(2, 0, 0);
        if (s0 & 0x2000) {
            FUN_0014e3f0(294, 0);
            g_9e9720 = (FUN_001a3420(0, 0, 0x2000) != 0) ^ 1;
            task_create(FUN_0032fe70, s_405580, 0, 0, 0);
            g_1dde7e0 = 0;
            g_1dde810 = 0;
            g_1dde818 = 4;
        } else if (s0 & 0x4000) {
            FUN_0014e3f0(318, 0);
            g_1dde818 = 2;
        } else if (s0 & 0x200) {
            FUN_0014e3f0(294, 0);
            g_1dde818 = 5;
            if (++g_1dde808 >= 40)
                g_1dde808 = 0;
        } else if (s0 & 0x100) {
            FUN_0014e3f0(294, 0);
            g_1dde818 = 5;
            if (--g_1dde808 < 0)
                g_1dde808 = 39;
        }
        break;
    case 4:
        if (g_1dde810 & 8) {
            FUN_00353470();
            g_challenge.b00 = g_1dde808;
            g_settings.opt0 = 1;
            g_settings.opt3 = 0;
            g_challenge.h3a = 99;
            g_challenge.b45 = 5;
            g_challenge.b46 = 5;
            g_1dde808 = 2;
            g_settings.playStyle = g_3d9810[g_challenge.b00][1];
            g_challenge.b2c = g_3d9810[g_challenge.b00][0];
            if (g_challenge.b2c == 253) {
                p = g_1dde830;
                for (i = 0; i < 48; i++) {
                    if (i > 32 && i < 38)
                        *p = 0;
                    else
                        *p = 255;
                    p++;
                }
                for (i = 0; i < 3; i++)
                    g_challenge.b2d[i] = FUN_0033de90();
                g_challenge.b2c = 0;
            }
            if (g_challenge.b2c == 252) {
                g_challenge.b2d[0] = 0;
                g_challenge.b2d[1] = 4;
                g_challenge.b2d[2] = 2;
                g_challenge.b2c = 0;
            }
            if (g_challenge.b2c == 241) {
                g_challenge.b2d[0] = 30;
                g_challenge.b2d[1] = 31;
                g_challenge.b2d[2] = 32;
                g_challenge.b2c = 0;
            }
            g_1dde808 = 0;
            g_challenge.b30 = 3;
            if (g_settings.playStyle == 1) {
                g_1dde808 = 2;
                g_challenge.b30 = 1;
            }
            g_challenge.perSide[0] = 112;
            g_challenge.perSide[1] = 112;
            g_challenge.h40 = 112;
            g_challenge.h42 = 112;
            g_1d4d918 = 0;
            g_1dfbf20 = g_3d9870[g_challenge.b00];
            g_1dfbf20();
            FUN_00331460(g_9e9720);
            FUN_00352210();
            g_1dde818 = 10;
        }
        break;
    case 5:
        g_1dde800 = g_1dde808 % 10;
        g_1dde7f8 = g_1dde808 / 10;
        FUN_00301ae0(g_1dde808, 10);
        task_create(FUN_00352f40, s_405580, 0, 0, 0);
        g_1dfbf28 = 0.95f;
        g_1dde818 = 3;
        break;
    case 9:
        g_1dde7d0++;
        if (g_1dde7d0 > 30) {
            FUN_00156380((int)FUN_003303d0);
            g_1dde820 = 0;
            g_1dde818 = 9;
            g_1dde800 = 4;
            g_1dde7f8 = 0;
            g_gameMode = 0;
            FUN_0030d630();
            FUN_00156380((int)FUN_003303d0);
        }
        break;
    }
}
