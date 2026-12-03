#include "symbols.h"
/* net_listMenuBackToOption 0x349390, 752 bytes */
extern char s_3d6750[];
extern char s_3d69b0[];
extern char s_3d6bc0[];
extern char s_3d6af0[];
extern char s_3d6d70[];
extern char s_3d6da0[];
extern char s_3d6dc0[];
extern char s_3d6df0[];
extern char s_3d6e10[];
extern char s_3d6e50[];
extern char s_3d6e90[];
extern char s_3d6ed0[];
extern void FUN_002099d0(void (*)(void));
extern void FUN_0020e370(int, int, int, char *, char *);
extern void FUN_0020e440(int, int, char *, char *);
extern void FUN_0020e4e0(int, int, int, char *, char *);
extern void FUN_0020dda0(int, int, char *);
extern char s_3d6a50[];

/* desc: Leaves the list menu for the option menu with the cursor on its list item. */
void net_listMenuBackToOption(void)
{
    g_1de4378 = 4;
    FUN_002099d0(net_optionMenuSetup);
}

void func_003493B0(void)
{
    int a = g_1de4378 % 20;
    int b = g_1de4378 / 20;

    FUN_0020a460();
    FUN_0020e310(s_3d6750, s_3d69b0);
    FUN_0020e910(a, s_3d6750, s_3d6bc0);
    FUN_0020e370(10, 0, 24, s_3d6750, s_3d6af0);
    {
        int i;
        unsigned char *p;
        int y2;
        int y;
        p = (unsigned char *)g_9bef90;
        i = 0;
        y2 = 120;
        y = 0;
        for (; i < 10; i++) {
            if (*(unsigned short *)p != 0xffff) {
                FUN_0020a660(3, 0);
                FUN_0020dda0(64, y2, (char *)p);
                FUN_0020e4e0(p[0x20], 0, y, s_3d6750, s_3d6d70);
                FUN_0020e440(0, y, s_3d6750, s_3d6da0);
            }
            p += 34;
            y2 += 24;
            y += 24;
        }
    }
    {
        unsigned char *p;
        int off;
        int y2;
        int y;
        int i;
        i = 0;
        p = (unsigned char *)g_9bef90;
        off = 0;
        y2 = 120;
        y = 0;
        for (; i < 10; i++) {
            if (*(unsigned short *)(p + 0x154) != 0xffff) {
                FUN_0020a660(4, 0);
                FUN_0020dda0(336, y2, (char *)g_9bef90 + (off + 0x154));
                FUN_0020e4e0(p[0x174], 0, y, s_3d6750, s_3d6dc0);
                FUN_0020e440(0, y, s_3d6750, s_3d6df0);
            }
            p += 34;
            off += 34;
            y2 += 24;
            y += 24;
        }
    }
    if (g_1de4378 >= 20) {
        if (a < 10) {
            int o = a * 24;
            FUN_0020e440(0, o, s_3d6750, s_3d6e10);
            FUN_0020e4e0(b - 1, 0, o, s_3d6750, s_3d6e90);
        } else {
            int o = (a - 10) * 24;
            FUN_0020e440(0, o, s_3d6750, s_3d6e50);
            FUN_0020e4e0(b - 1, 0, o, s_3d6750, s_3d6ed0);
        }
    }
}
/* desc: Draws the second registered name list, the g_9bece0 counterpart of the draw at 0x3493b0. */
void net_nameListDrawSecond(void)
{
    int a = g_1de4378 % 20;
    int b = g_1de4378 / 20;

    FUN_0020a460();
    FUN_0020e310(s_3d6750, s_3d6a50);
    FUN_0020e910(a, s_3d6750, s_3d6bc0);
    FUN_0020e370(10, 0, 24, s_3d6750, s_3d6af0);
    {
        int i;
        unsigned char *p;
        int y2;
        int y;
        p = (unsigned char *)g_9bece0;
        i = 0;
        y2 = 120;
        y = 0;
        for (; i < 10; i++) {
            if (*(unsigned short *)p != 0xffff) {
                FUN_0020a660(3, 0);
                FUN_0020dda0(64, y2, (char *)p);
                FUN_0020e4e0(p[0x20], 0, y, s_3d6750, s_3d6d70);
                FUN_0020e440(0, y, s_3d6750, s_3d6da0);
            }
            p += 34;
            y2 += 24;
            y += 24;
        }
    }
    {
        unsigned char *p;
        int off;
        int y2;
        int y;
        int i;
        i = 0;
        p = (unsigned char *)g_9bece0;
        off = 0;
        y2 = 120;
        y = 0;
        for (; i < 10; i++) {
            if (*(unsigned short *)(p + 0x154) != 0xffff) {
                FUN_0020a660(4, 0);
                FUN_0020dda0(336, y2, (char *)g_9bece0 + (off + 0x154));
                FUN_0020e4e0(p[0x174], 0, y, s_3d6750, s_3d6dc0);
                FUN_0020e440(0, y, s_3d6750, s_3d6df0);
            }
            p += 34;
            off += 34;
            y2 += 24;
            y += 24;
        }
    }
    if (g_1de4378 >= 20) {
        if (a < 10) {
            int o = a * 24;
            FUN_0020e440(0, o, s_3d6750, s_3d6e10);
            FUN_0020e4e0(b - 1, 0, o, s_3d6750, s_3d6e90);
        } else {
            int o = (a - 10) * 24;
            FUN_0020e440(0, o, s_3d6750, s_3d6e50);
            FUN_0020e4e0(b - 1, 0, o, s_3d6750, s_3d6ed0);
        }
    }
}
