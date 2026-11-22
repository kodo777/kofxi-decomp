/* NON-MATCHING best attempt: best 87.8%: size now 784=784 (tail fixed: break + early-exit 'if (!f()) break;' in cases 0x22/0x40 instead of return/if-body removed the duplicated li a0,1 after beql and the unfilled b delay slot); switch(g_415958) vs local st copy no change; remaining diff is pure register allocation in dispatch/case 0/case 0x20/0x10 loops (target switch var a2, 0x10 a1, 1 a3, 0xff a2, 3 a1, playStyle a0, s0/s1 swapped in 0x10 loop; ours a1/a0/v0/a3/a2/a1) - permuter candidate */
#include "symbols.h"

extern int           g_415958;
extern unsigned char g_4159a0, g_4159a1, g_4159a2, g_4159a3, g_4159a9, g_4159aa;
extern unsigned char g_4159a8, g_4159b0, g_4159b1, g_4159b8;
extern int           g_4159c0[];
extern int           g_415608;
typedef struct T610 { int a, b, c; } T610;
extern T610          g_415610[];
extern char s_3dc4f0[], s_35d840[], s_35c8a0[], s_35c960[];

extern void FUN_00131480(int);
extern void FUN_0014bd10(void);
extern int  FUN_0014bd50(int);
extern void FUN_00322030(void);
extern int  FUN_003036a0(void);
extern void FUN_003036d0(char *);

#pragma opt_unroll_loops off
/* FUN_00131170 0x131170, 784 bytes */
void FUN_00131170(int arg)
{
    int i;
    Side *s;

    switch (g_415958) {
    case 0:
        g_4159b0 = 0;
        g_4159b1 = 1;
        g_4159b8 = 0;
        g_4159a8 = 0;
        g_4159a9 = 1;
        g_4159a0 = 0xFF;
        g_415958 = 0x10;
        g_4159aa = 0xFF;
        g_4159a1 = 0xFF;
        g_4159a2 = 0xFF;
        g_4159a3 = 0xFF;
        for (i = 0, s = g_sides; i < 4; i++, s++) {
            if (!(s->b50 & 1) || s->b0a != 1) {
                s->member[0].m01 = 0xFF;
                s->member[0].charaId = 0xFF;
                s->member[1].m01 = 0xFF;
                s->member[1].charaId = 0xFF;
                s->member[2].m01 = 0xFF;
                s->member[2].charaId = 0xFF;
                s->b05 = 3;
                if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
                    s->b05 = 1;
                }
                s->b50 &= 0xFE;
            }
            s->b50 &= 0xFD;
        }
        g_415bf8 = 0;
    case 0x10:
        FUN_0032c890(1, FUN_0032cf10(s_3dc4f0, 0x600000));
        {
            unsigned k;
            for (k = 0; k < 54; k++) {
                g_4159c0[k] = FUN_0032c8b0(1, k + 1);
            }
        }
        g_415958 = 0x20;
        break;
    case 0x20:
        {
            unsigned u;
            int *src = g_4159c0;
            T610 *dst = g_415610;
            for (u = 0; u < 54; u++) {
                dst->c = *src;
                src++;
                dst++;
            }
        }
        g_415958 = 0x21;
    case 0x21:
        FUN_003036d0(s_35d840);
        g_415958 = 0x22;
        break;
    case 0x22:
        if (!FUN_003036a0())
            break;
        FUN_00197ff0();
        FUN_0018f460();
        g_415958 = 0x23;
        break;
    case 0x23:
        g_415608 = FUN_0032c8b0(1, 0x37);
        FUN_00322030();
        g_415958 = 0x30;
        break;
    case 0x30:
        FUN_003221b0(FUN_0032c8b0(1, 0), 0, s_35d840, s_35c8a0, s_35c960, 0, 0);
        FUN_0018f460();
        g_415958 = 0x40;
        FUN_0014bd10();
        break;
    case 0x40:
        if (!FUN_0014bd50(1))
            break;
        g_415958 = 0;
        scene_change(FUN_00131480, arg);
        break;
    }
}
