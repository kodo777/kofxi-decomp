#include "symbols.h"
#include "menuctx.h"

extern char g_9bea26[];
extern void FUN_00203960(unsigned char *a, unsigned char *b, unsigned char *c, int d, int e);
extern void FUN_00203ba0(int a, int b, int c, int d, int e);
extern unsigned char FUN_00342c10(int a, int b, int c);
extern unsigned char FUN_00342ca0(int a, int b, int c);
extern void FUN_00205250(void);

/* FUN_00205650 0x205650, 256 bytes */
void FUN_00205650(void)
{
    unsigned char r, g, b;
    FUN_00203960(&r, &g, &b, g_menuCtx->f65, g_menuCtx->f64 + 1);
    r = FUN_00342c10(32, r, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
    g = FUN_00342ca0(32, g, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
    b = FUN_00342ca0(32, b, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
    FUN_00203ba0(r, g, b, g_menuCtx->f65, g_menuCtx->f64 + 1);
    FUN_00205250();
}
