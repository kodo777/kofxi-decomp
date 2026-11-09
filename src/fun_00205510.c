#include "symbols.h"
#include "menuctx.h"

extern char g_9bea26[];
extern void FUN_00203960(unsigned char *a, unsigned char *b, unsigned char *c, int d, int e);
extern void FUN_00203ba0(int a, int b, int c, int d, int e);
extern unsigned char FUN_00342b80(int a, int b, int c);
extern void FUN_00205250(void);

/* FUN_00205510 0x205510, 320 bytes */
void FUN_00205510(void)
{
    unsigned char a, b, c;
    FUN_00203960(&a, &b, &c, g_menuCtx->f65, g_menuCtx->f64 + 1);
    switch (g_menuCtx->f68) {
    case 0:
        a = FUN_00342b80(32, a, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
        break;
    case 1:
        b = FUN_00342b80(32, b, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
        break;
    case 2:
        c = FUN_00342b80(32, c, *(unsigned short *)(g_9bea26 + g_9e9480 * 12));
        break;
    }
    FUN_00203ba0(a, b, c, g_menuCtx->f65, g_menuCtx->f64 + 1);
    FUN_00205250();
}
