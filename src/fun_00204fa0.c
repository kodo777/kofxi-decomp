#include "symbols.h"
#include "menuctx.h"

typedef struct { unsigned short x, y; } P2;
extern P2 g_39a1a0, g_39a1a4, g_39a1a8;
extern char s_399f80[];
extern void FUN_00203960(unsigned char *a, unsigned char *b, unsigned char *c, int d, int e);
extern void FUN_00204480(int a0, int a1, char *a2);

#define CALL(g, v) { P2 *p = (P2 *)&g; FUN_00204480(p->x + v * 4, p->y, s_399f80); }

void FUN_00204fa0(int arg0) {
    unsigned char a, b, c;
    FUN_00203960(&a, &b, &c, g_menuCtx->f65, g_menuCtx->f64 + 1);
    if (arg0 != 0) {
        CALL(g_39a1a0, a)
        CALL(g_39a1a4, b)
        CALL(g_39a1a8, c)
    }
    if (arg0 == 0) {
        switch (g_menuCtx->f68) {
        case 0:
            CALL(g_39a1a0, a)
            break;
        case 1:
            CALL(g_39a1a4, b)
            break;
        case 2:
            CALL(g_39a1a8, c)
            break;
        }
    }
}
