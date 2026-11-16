/* NON-MATCHING best attempt: best 99.4%: case-2 regalloc fixed by writing the row-store index as *(int *)((char *)g_1dde7f0 + j*4) (defeats CSE, gives the post-call reload) + task_create(...)->data->f1c = i in one statement; left: case-1 second task_create loop keeps (i&0xffff) in s1 instead of a1 and schedules move t0 before it; try a temp for i / unsigned short cast at the store */
#include "symbols.h"

typedef struct TData {
    char pad[0x1c];
    int f1c;
} TData;

typedef struct TObj {
    char pad[0x10];
    TData *data;
} TObj;

extern TObj *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern char s_404648[];
extern void FUN_00332f20(void);
extern void FUN_00333180(void);
extern void FUN_00331760(void);
extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(void (*fn)(void), int a, signed char b, int c, int d, int e);
extern void FUN_00330010(void (*fn)(void), int a, signed char b, int c, int d, int e);
extern void FUN_00336ea0(void (*fn)(void), int v, int a, int b, int c, int d);
extern int g_1dde7f4;
extern int FUN_003365e0(signed char a, signed char b, signed char c);
extern int FUN_003366d0(signed char a, signed char b, signed char c);
extern void FUN_0014e3f0(int, int);
extern void FUN_001a2e20(unsigned char);
extern void FUN_001a30f0(unsigned char, int);
extern int g_1dde7f0[];
extern signed char g_9cb250[];

/* FUN_00332980 0x332980, 1440 bytes */
void FUN_00332980(void)
{
    int e;
    unsigned short m;
    int n;
    unsigned short j;
    unsigned short i;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde7f4 = 0;
        g_1dde7f0[0] = 0;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 13) {
            for (i = 0; i < 2; i++) {
                switch (g_1dde7c8) {
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10:
                    task_create(FUN_00332f20, s_404648, 0, 52, 0);
                    if (i == 0) {
                        FUN_00336ea0(FUN_00332f20, i, g_1dde7c8, -192, (g_1dde7c8 - 1) * 32 + 80, 96);
                    } else {
                        FUN_00336ea0(FUN_00332f20, i, g_1dde7c8, 640, (g_1dde7c8 - 1) * 32 + 80, 352);
                        g_1dde7c8++;
                    }
                    break;
                }
            }
            switch (g_1dde7c8) {
            case 0:
                FUN_0032ff70(FUN_00332f20, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 11:
                FUN_00330010(FUN_00332f20, 0, 11, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 12:
                FUN_0032ff70(FUN_00332f20, 1, 12, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            for (i = 0; i < 2; i++) {
                task_create(FUN_00333180, s_404648, 0, 52, 0)->data->f1c = i;
            }
        }
        g_1dde7d0++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            j = i;
            n = j + 1;
            m = ((unsigned short *)((char *)&g_9bea20 + j * 12))[1];
            g_1dde7f0[j] = (signed char)FUN_003365e0(g_1dde7f0[j], 10, n);
            if (m & 1) {
                FUN_0014e3f0(294, 0);
                FUN_001a2e20(i);
            } else if (g_1dde7f0[j] < 8) {
                {
                    signed char *row = &g_9cb250[j * 9];
                    row[*(int *)((char *)g_1dde7f0 + j * 4)] = FUN_003366d0(row[g_1dde7f0[j]], 13, n);
                }
            } else if (g_1dde7f0[j] == 8) {
                if (m & 0xa0) {
                    ((unsigned char *)g_9cb250)[j * 9 + 8] = FUN_003366d0(g_9cb250[j * 9 + 8], 2, n);
                    if (((unsigned char *)g_9cb250)[j * 9 + 8])
                        FUN_001a30f0(i, 20);
                } else if (m & 0x2000) {
                    FUN_0014e3f0(293, 0);
                    ((unsigned char *)g_9cb250)[j * 9 + 8] ^= 1;
                    if (((unsigned char *)g_9cb250)[j * 9 + 8])
                        FUN_001a30f0(i, 20);
                }
            }
            e = m & 0x2000;
            if ((e && g_1dde7f0[j] == 9) || (m & 0x4000)) {
                FUN_001a3180();
                if (e)
                    FUN_0014e3f0(294, 0);
                else
                    FUN_0014e3f0(318, 0);
                g_1dde818 = 3;
            }
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00331760);
            g_1dde820 = 1;
            g_1dde800 = 1;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
