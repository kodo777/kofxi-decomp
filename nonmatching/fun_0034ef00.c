/* NON-MATCHING best attempt: best 91.9%: volatile cast on g_1dfbe90 helped; remaining diffs: li a0,3 arg ordering for 1a3420 call, a1=0 zero-reg reuse in packed word expr (0x10c word), t0/t1 vs a4/a5 regalloc in the 0x34f1f0 branch, g_9e9500 clamp uses a0 not v1 */
#include "symbols.h"

extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern int FUN_001a3420(int, int, int);
extern int FUN_00342af0(int, int, int);
extern void FUN_00343580(void *);
extern void FUN_0034f560(void);
extern void FUN_0034f5a0(void);
extern void FUN_0034f670(void);
extern void FUN_00350150(void);
extern void FUN_00350250(void);
extern void FUN_0034e160(void);
extern void FUN_003507f0(void);
extern char s_9e9550[];
extern int g_1de4368;
extern char *g_3d4088;
extern char D_9e9570[];

/* FUN_0034ef00 0x34EF00, 1088 bytes */
void FUN_0034ef00(void)
{
    int buf[0x37c / 4];
    int s0, s1, i, cnt;
    char *p;
    unsigned char v, t;
    int z;

    (*(volatile unsigned short *)&g_1dfbe90)++;
    if (*(volatile unsigned short *)&g_1dfbe90 >= 300) {
        FUN_002099d0(FUN_0034e160);
        return;
    }
    s1 = FUN_001a3420(3, 2, 0) & 0xFFFF;
    s0 = g_1de4370;
    if (s1 & 0x200) {
        if (s0 < g_1de4368) {
            FUN_0014e3f0(0x125, 0);
            g_1de4370 = g_1de4370 + 1;
        } else {
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (s1 & 0x100) {
        if (g_1de4370 != 0) {
            FUN_0014e3f0(0x125, 0);
            g_1de4370 = g_1de4370 - 1;
        } else {
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (s0 != g_1de4370) {
        FUN_002099d0(FUN_0034e160);
        return;
    }
    cnt = 0;
    p = g_3d4088;
    for (i = 0; i < 7; i++) {
        if (*(unsigned char *)(p + 0x40) != 0) cnt++;
        p += 0x4C;
    }
    if (cnt < g_1de4378) g_1de4378 = cnt;
    if (cnt != 0) {
        g_1de4378 = FUN_00342af0((cnt + 1) & 0xFF, (unsigned char)g_1de4378, s1) & 0xFF;
    }
    if (s1 & 0x2000) {
        char *q = g_1de4378 * 0x4C + g_3d4088;
        unsigned char a = *(unsigned char *)(q + 0x40);
        if (a == 0) {
            FUN_0014e3f0(0x126, 0);
            if (g_1dedd90 != 0 && g_1dfbea9 != 0) {
                g_1dfbe70 = 0;
                FUN_002099d0(FUN_0034f670);
                return;
            }
            FUN_001272d8(buf, 0, 0x37C);
            if (g_1dedd90 == 0) v = g_9e94f0; else v = g_9e94f8;
            z = 0;
            buf[1] = z;
            buf[0] = 1;
            g_1de4308 = g_1dfbea8;
            buf[2] = 0;
            buf[0xdc / 4] = (((((z + g_1dfbeaa) << 8) + v) << 8) + g_1dfbea9) * 256 + g_1dfbea8;
            FUN_00129f70(&buf[0x50 / 4], s_9e9550);
            FUN_0020fe58(g_1ddeab8, 0x1110, buf, 0x37C);
            FUN_00347260(FUN_00350150);
        } else if (*(unsigned char *)(q + 0x41) == 0) {
            if (a == 1) {
                int off;
                char *r;
                FUN_0014e3f0(0x126, 0);
                off = g_1de4378 * 0x4C;
                r = (char *)(off + (int)g_3d4088);
                g_1de4308 = *(unsigned char *)(r + 0x44);
                g_3d40b0 = *(int *)(r + 0x48);
                t = *(unsigned char *)(r + 0x43);
                g_9e9500 = t;
                if (g_1dedd90 != 0) {
                    if (t <= 0) { t = 1; g_9e9500 = 1; }
                    if (t >= 100) g_9e9500 = 99;
                }
                FUN_00129f70(D_9e9570, g_3d4088 + off + 0x20);
                FUN_002099d0(FUN_00350250);
                return;
            }
            if (a != 0) FUN_002099d0(FUN_0034f560);
        } else {
            FUN_002099d0(FUN_0034f5a0);
        }
    } else if (s1 & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        FUN_00343580(FUN_003507f0);
    }
}
