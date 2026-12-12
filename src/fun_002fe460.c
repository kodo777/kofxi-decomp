#include "symbols.h"
void FUN_0011e6d8(int a, int b, char *c, int d);
void FUN_0011e800(int a, int b, char *c);
void FUN_0011e838(int a);
void FUN_0011ea88(int a, void *b, int c);
void FUN_0011eba0(int a, void *b, int c);
void FUN_0011f208(int a, int b, char *c, int d);
int save_readFile(void);
extern void *g_1cb0c50;
extern void *g_1cb0c48;
extern char s_4030d8[];

/* save_writeSysFiles 0x2FE460, 784 bytes */
/* desc: Creates the BISLPS-25660SYS save dir and writes the data file, kof.ico and icon.sys to the memory card. */
int save_writeSysFiles(void)
{
    int r;
    int h;

    FUN_0011e800(0, 0, "/BISLPS-25660SYS");
    FUN_0011ed18(0, 0, &r);
    if (r < 0 && r != -4) {
        return 0;
    }
    FUN_0011f208(0, 0, "/BISLPS-25660SYS", 0);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e6d8(0, 0, "BISLPS-25660SYS", 0x202);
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
    file_loadDataSync("MC\\KOF.ICO", (int)g_1cb0c48);
    FUN_0011e6d8(0, 0, "kof.ico", 0x202);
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
    file_loadDataSync("MC/ICON.SYS", (int)g_1cb0c48);
    FUN_0011e6d8(0, 0, "icon.sys", 0x202);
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
/* save_readSysFiles 0x2FE770, 784 bytes */
/* desc: Reads and size-checks icon.sys, kof.ico and the BISLPS-25660SYS data file from the memory card. */
int save_readSysFiles(void)
{
    int r;
    int h;
    int bad = 0;

    FUN_0011f208(0, 0, "/BISLPS-25660SYS", 0);
    FUN_0011ed18(0, 0, &r);
    if (r < 0) {
        return 0;
    }
    FUN_0011e6d8(0, 0, "icon.sys", 1);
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
    FUN_0011e6d8(0, 0, "kof.ico", 1);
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
    FUN_0011e6d8(0, 0, "BISLPS-25660SYS", 1);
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
    return save_readFile();
}
