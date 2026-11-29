#include "symbols.h"
void FUN_0011e6d8(int, int, char *, int);
void FUN_0011e838(int);
void FUN_0011ea88(int, void *, int);
void FUN_0011f208(int, int, char *, int);
void FUN_00271cc8(void *, void *, int);

extern char s_403160[], s_403180[], s_4030d8[];
extern void *g_1cb0c50;

/* FUN_00300a60 0x300A60, 336 bytes */
int FUN_00300a60(void)
{
    int fd;
    int h;

    FUN_0011f208(0, 0, s_403160, 0);
    FUN_0011ed18(0, 0, &fd);
    if (fd < 0) {
        return 0;
    }
    FUN_0011e6d8(0, 0, s_403180, 1);
    FUN_0011ed18(0, 0, &fd);
    h = fd;
    if (h < 0) {
        return 0;
    }
    FUN_0011ea88(h, g_1cb0c50, 0x400);
    FUN_0011ed18(0, 0, &fd);
    if (fd < 0) {
        return 0;
    }
    FUN_0011e838(h);
    FUN_0011ed18(0, 0, &fd);
    if (fd < 0) {
        return 0;
    }
    FUN_0011f208(0, 0, s_4030d8, 0);
    FUN_0011ed18(0, 0, &fd);
    if (fd < 0) {
        return 0;
    }
    FUN_00271cc8(g_1cb0c50, g_1c09c20, 0x400);
    return 1;
}
