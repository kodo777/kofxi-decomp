#include "symbols.h"

extern void *g_1cb0c50;
extern void *g_1cb0c48;
extern char s_403070[], s_403090[], s_4030b0[], s_4030c8[];
extern char s_4030d8[];
void FUN_0011f208(int a, int b, char *c, int d);
void FUN_0011e6d8(int a, int b, char *c, int d);
void FUN_0011ea88(int a, void *b, int c);
void FUN_0011e838(int a);
int FUN_002fd760(void);

/* FUN_002fe770 0x2FE770, 784 bytes */
int FUN_002fe770(void)
{
    int r;
    int h;
    int bad = 0;

    FUN_0011f208(0, 0, s_403070, 0);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e6d8(0, 0, s_4030c8, 1);
    FUN_0011ed18(0, 0, &r);
    h = r;
    if (h < 0) {
        return 0;
    }
    FUN_0011ea88(h, g_1cb0c48, 0x3C4);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        bad = 1;
    }
    if (r != 0x3C4) {
        bad = 1;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    if (bad) {
        return 0;
    }
    FUN_0011e6d8(0, 0, s_4030b0, 1);
    FUN_0011ed18(0, 0, &r);
    h = r;
    if (h < 0) {
        return 0;
    }
    FUN_0011ea88(h, g_1cb0c48, 0xC5F8);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        bad = 1;
    }
    if (r != 0xC5F8) {
        bad = 1;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    if (bad) {
        return 0;
    }
    FUN_0011e6d8(0, 0, s_403090, 1);
    FUN_0011ed18(0, 0, &r);
    h = r;
    if (h < 0) {
        return 0;
    }
    FUN_001272d8(g_1cb0c50, 0, 0x295B8);
    FUN_0011ea88(h, g_1cb0c50, 0x295B8);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        bad = 1;
    }
    if (r != 0x295B8) {
        bad = 1;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    if (bad) {
        return 0;
    }
    FUN_0011f208(0, 0, s_4030d8, 0);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    return FUN_002fd760();
}
