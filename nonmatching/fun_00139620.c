/* NON-MATCHING best attempt: best 96.6%: size identical; only state++ scheduling in case 0 differs (target does lbu/addiu/sb before li a0,N; ours hoists the arg setup) and jump table named @N. Tried: case order 1,2,3, volatile state, x=x+1 (worse 93.5%) */
#include "symbols.h"

typedef struct { char pad[0x10]; char *data; } TaskRec;
extern TaskRec *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_00139d50(void);
extern void FUN_0013a500(void);
extern int FUN_00323b40(int a, int b);
extern void FUN_00350d80(void);
extern void FUN_0014e340(void);
extern void gfx_setFadeColors();

extern char s_3dc650[];
extern char s_3dc688[];
extern volatile unsigned char g_4158b0;
extern int g_415898;
extern short g_415960;
extern short g_415968;
extern short g_41596a;
extern short g_415970;
extern short g_415972;
extern TaskRec *g_415c00;
extern TaskRec *g_415c04;
extern TaskRec *g_415c14;
extern TaskRec *g_415c08[2];
extern TaskRec *g_415c10[2];
extern TaskRec *g_415c18[2];

/* FUN_00139620 0x139620, 1840 bytes */
void FUN_00139620(void)
{
    int i;
    int n;
    TaskRec *t;
    char *d;

    switch (g_4158b0) {
    case 0:
        if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
            g_4158b0 = 3;
        } else {
            FUN_00323890(90, 1, 0);
            g_4158b0++;
            if (FUN_00323b40(90, 0)) {
                g_4158b0++;
                switch (g_sides[0].b05) {
                case 1:
                    FUN_00323890(10, 1, 0);
                    FUN_00323890(83, 1, 0);
                    g_415898 = 83;
                    break;
                case 2:
                    FUN_00323890(11, 1, 0);
                    FUN_00323890(84, 1, 0);
                    g_415898 = 84;
                    break;
                case 3:
                    FUN_00323890(12, 1, 0);
                    FUN_00323890(85, 1, 0);
                    g_415898 = 85;
                    break;
                }
                switch (g_sides[1].b05) {
                case 1:
                    FUN_00323890(39, 1, 0);
                    FUN_00323890(86, 1, 0);
                    break;
                case 2:
                    FUN_00323890(40, 1, 0);
                    FUN_00323890(87, 1, 0);
                    break;
                case 3:
                    FUN_00323890(41, 1, 0);
                    FUN_00323890(88, 1, 0);
                    break;
                }
                g_4158b0++;
                if (FUN_00323b40(g_415898, 0)) {
                    if (g_gameMode == 13)
                        FUN_00350d80();
                    t = task_create(FUN_00139d50, s_3dc650, 10, 12, 0);
                    d = t->data;
                    d[0] = 0;
                    d[1] = 0;
                    *(int *)(d + 4) = 0;
                    g_415c10[(unsigned char)d[0]] = t;
                    t = task_create(FUN_00139d50, s_3dc650, 10, 12, 0);
                    d = t->data;
                    d[0] = 1;
                    d[1] = 0;
                    *(int *)(d + 4) = 0;
                    g_415c10[(unsigned char)d[0]] = t;
                    t = task_create(FUN_0013a500, s_3dc688, 11, 5, 0);
                    d = t->data;
                    d[0] = 0;
                    d[1] = 0;
                    d[2] = 0;
                    d[3] = 0;
                    d[4] = 0;
                    g_415c18[(unsigned char)d[0]] = t;
                    t = task_create(FUN_0013a500, s_3dc688, 11, 5, 0);
                    d = t->data;
                    d[0] = 1;
                    d[1] = 0;
                    d[2] = 0;
                    d[3] = 0;
                    d[4] = 0;
                    g_415c18[(unsigned char)d[0]] = t;
                    g_415c00->data[1] = -1;
                    g_415c04->data[1] = -1;
                    g_4158b0++;
                }
            }
        }
        break;
    case 1:
        if (g_gameMode == 13) {
            g_415972--;
            if (g_415972 < 0) {
                g_415972 = 60;
                g_415970--;
            }
            if (g_415970 < 0) {
                g_415960 = 1;
                g_415970 = 0;
            }
        }
        for (i = 0; i < 2; i++) {
            char *src = g_415c18[i]->data;
            char *dst = g_415c08[i]->data;
            dst[1] = src[1];
            switch (src[1]) {
            case 3: dst[1] = 48; break;
            case 2: dst[1] = 32; break;
            case 1: dst[1] = 16; break;
            case 0: dst[1] = 0; break;
            }
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            if (g_415c10[i]->data[1] == 50)
                n++;
        }
        if (n == 2)
            g_4158b0++;
        break;
    case 2:
        if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
            g_41596a = 60;
            g_415968 = 0;
            g_4158b0 = 7;
        } else {
            g_415c10[0]->data[1] = 64;
            g_415c14->data[1] = 64;
            g_4158b0++;
        }
        break;
    case 3:
        n = 0;
        for (i = 0; i < 2; i++) {
            if (g_415c10[i]->data[1] == 80)
                n++;
        }
        if (n == 2) {
            g_41596a = 60;
            g_415968 = 0;
            g_4158b0++;
        }
        break;
    case 4:
        g_41596a--;
        if (g_41596a < 0) {
            g_41596a = 60;
            g_415968--;
        }
        if (g_415968 < 0) {
            g_415960 = 1;
            g_415968 = 0;
        }
        if (g_415960)
            g_4158b0++;
        break;
    case 5:
        FUN_0014e340();
        FUN_00323890(62, 1, 0);
        g_4158b0++;
        if (FUN_00323b40(62, 0)) {
            g_4158b0++;
            gfx_setFadeColors(0, 0, 0);
            g_4158a8 = 1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
}
