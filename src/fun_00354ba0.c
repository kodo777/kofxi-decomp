#include "symbols.h"
#include "challenge.h"

extern int FUN_00354160(void);

/* FUN_00354ba0 0x354BA0 */
int FUN_00354ba0(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b30 = 1;
        g_challenge.b44 = 0xF8;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        break;
    }
    return FUN_00354160();
}

/* 0x354BF0 */
int func_00354BF0(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b30 = 1;
        g_challenge.b44 = 12;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        break;
    }
    return FUN_00354160();
}

/* 0x354C40 */
int func_00354C40(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.flags |= 0x80000;
        (*(int *)&g_challenge.w24) = 0;
        g_challenge.b09 = 10;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        if (g_challenge.w0c & 0x4000000) {
            g_challenge.w0c &= 0xFBFFFFFF;
            if (++(*(int *)&g_challenge.w24) >= 10) {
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
