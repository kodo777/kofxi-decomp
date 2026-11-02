#include "symbols.h"
#include "menuctx.h"


/* FUN_00205d60 0x205D60, 320 bytes */
void FUN_00205d60(unsigned char a, unsigned char b)
{
    int same = 0;
    unsigned char o = g_menuCtx->f500;
    if (a == o && b == g_menuCtx->f501) {
        same = 1;
    }
    if (g_menuCtx->fC != 0) {
        g_menuCtx->f4FB = 0;
        g_menuCtx->f4FD = 14;
        if (g_menuCtx->f501 < b) {
            g_menuCtx->f4FC = g_menuCtx->f501;
            g_menuCtx->f4FE = b;
        } else {
            g_menuCtx->f4FC = b;
            g_menuCtx->f4FE = g_menuCtx->f501;
        }
    } else if (same) {
        unsigned char t;
        g_menuCtx->f4FD = o;
        g_menuCtx->f4FB = o;
        t = g_menuCtx->f501;
        g_menuCtx->f4FE = t;
        g_menuCtx->f4FC = t;
    } else {
    if (g_menuCtx->f500 < a) {
        g_menuCtx->f4FB = g_menuCtx->f500;
        g_menuCtx->f4FD = a;
    } else {
        g_menuCtx->f4FB = a;
        g_menuCtx->f4FD = g_menuCtx->f500;
    }
    if (g_menuCtx->f501 < b) {
        g_menuCtx->f4FC = g_menuCtx->f501;
        g_menuCtx->f4FE = b;
    } else {
        g_menuCtx->f4FC = b;
        g_menuCtx->f4FE = g_menuCtx->f501;
    }
    }
}
