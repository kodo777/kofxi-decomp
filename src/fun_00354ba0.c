#include "symbols.h"

extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbed9;
extern unsigned char g_1dfbf00;
extern unsigned char g_1dfbf14;
extern unsigned int g_1dfbee4;
extern int g_1dfbef4;
extern int FUN_00354160(void);

/* FUN_00354ba0 0x354BA0 */
int FUN_00354ba0(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf00 = 1;
        g_1dfbf14 = 0xF8;
        g_1dfbed2 += 1;
        break;
    case 1:
        break;
    }
    return FUN_00354160();
}

/* 0x354BF0 */
int func_00354BF0(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf00 = 1;
        g_1dfbf14 = 12;
        g_1dfbed2 += 1;
        break;
    case 1:
        break;
    }
    return FUN_00354160();
}

/* 0x354C40 */
int func_00354C40(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee4 |= 0x80000;
        g_1dfbef4 = 0;
        g_1dfbed9 = 10;
        g_1dfbed2 += 1;
        break;
    case 1:
        if (g_1dfbedc & 0x4000000) {
            g_1dfbedc &= 0xFBFFFFFF;
            if (++g_1dfbef4 >= 10) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
