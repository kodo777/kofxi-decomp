#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[]; /* 0x3998A0 */

/* FUN_00205c80 0x205C80, 224 bytes */
void FUN_00205c80(int a, unsigned char b, char c, char d)
{
    g_menuCtx->f4F9 = D_3998A0[a & 0xFF];
    g_menuCtx->f4FA = (g_menuCtx->f1C != 0) ? g_menuCtx->f65 : b;
    g_menuCtx->f4FD = c;
    g_menuCtx->f4FB = c;
    g_menuCtx->f500 = c;
    g_menuCtx->f4FE = d;
    g_menuCtx->f4FC = d;
    g_menuCtx->f501 = d;
    g_menuCtx->f4FF = (g_menuCtx->f1C != 0);
    if (g_menuCtx->fC != 0) {
        g_menuCtx->f4FB = 0;
        g_menuCtx->f4FD = 14;
    }
    g_menuCtx->f8 = 1;
}
