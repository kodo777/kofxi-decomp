#include "symbols.h"

extern void *g_1cb0c50;
extern void *g_1cb0c48;
extern char s_403070[], s_403090[], s_4030a0[], s_4030b0[], s_4030b8[], s_4030c8[];
extern char s_4030d8[];
void FUN_0011e800(int a, int b, char *c);
void FUN_0011f208(int a, int b, char *c, int d);
void FUN_0011e6d8(int a, int b, char *c, int d);
void FUN_0011eba0(int a, void *b, int c);
void FUN_0011e838(int a);

/* FUN_002fe460 0x2FE460, 784 bytes */
int FUN_002fe460(void)
{
    int r;
    int h;

    FUN_0011e800(0, 0, s_403070);
    FUN_0011ed18(0, 0, &r);
    if (r < 0 && r != -4) {
        return 0;
    }
    FUN_0011f208(0, 0, s_403070, 0);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e6d8(0, 0, s_403090, 0x202);
    FUN_0011ed18(0, 0, &r);
    h = r;
    if (h < 0) {
        return 0;
    }
    FUN_0011eba0(h, g_1cb0c50, 0x295B8);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_001272d8(g_1cb0c48, 0, 0x10000);
    FUN_001a3db0(s_4030a0, (int)g_1cb0c48);
    FUN_0011e6d8(0, 0, s_4030b0, 0x202);
    FUN_0011ed18(0, 0, &r);
    h = r;
    if (h < 0) {
        return 0;
    }
    FUN_0011eba0(h, g_1cb0c48, 0xC5F8);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_001272d8(g_1cb0c48, 0, 0x10000);
    FUN_001a3db0(s_4030b8, (int)g_1cb0c48);
    FUN_0011e6d8(0, 0, s_4030c8, 0x202);
    FUN_0011ed18(0, 0, &r);
    h = r;
    if (h < 0) {
        return 0;
    }
    FUN_0011eba0(h, g_1cb0c48, 0x3C4);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011f208(0, 0, s_4030d8, 0);
    FUN_0011ed18(0, 0, &r);
    return r >= 0;
}
