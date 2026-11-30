#include "symbols.h"
#include "menuctx.h"
extern void FUN_0014e3f0(int, int);
extern int scene_setCurrent(int);
extern unsigned char menu_stepIndexUpDown(int a, int b, int c);
extern unsigned char menu_stepIndexLeftRight(int a, int b, int c);

extern unsigned short g_9bea26;
extern unsigned short g_9bf242;
#define PAD0 (*(unsigned short *)((char *)&g_9bea20 + g_9e9480 * 12))
#define PAD2 (*(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12))
#define PAD6 (*(unsigned short *)((char *)&g_9bea26 + g_9e9480 * 12))
#define F24 (*(int *)((char *)g_menuCtx + 0x24))
#define F6C (*(unsigned short *)((char *)g_menuCtx + 0x6c))

/* FUN_002094c0 0x2094C0, 624 bytes */
void FUN_002094c0(void)
{
    unsigned char old;
    unsigned int p;

    F24 = 0;
    F24 = PAD0 & 0x800;
    FUN_002054b0();
    old = g_menuCtx->f68;
    g_menuCtx->f68 = menu_stepIndexUpDown(3, old, PAD6);
    if (old == g_menuCtx->f68) {
        if (menu_stepIndexLeftRight(3, 1, PAD6) != 1) {
            if (F24 != 0) {
                FUN_00205650();
            } else {
                FUN_00205510();
            }
        }
    }
    p = PAD2;
    if (p & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        FUN_002041d0(1);
        scene_setCurrent((int)FUN_00208cf0);
    } else if (p & 0x4000) {
        MenuCtx *c;
        FUN_0014e3f0(0x13e, 0);
        c = g_menuCtx;
        ((unsigned short (*)[0x200])&g_9bf242)[c->f5C][c->f64 + c->f20 * 256 + c->tbl[c->f5C * 16 + c->f65] * 16] =
            *(unsigned short *)((char *)c + 0x6c);
        FUN_00205250();
        FUN_002054b0();
        FUN_002041d0(1);
        scene_setCurrent((int)FUN_00208cf0);
    }
    if (PAD2 & 1) {
        FUN_00205800(g_menuCtx->f65, g_menuCtx->f64 + 1);
        FUN_0014e3f0(0x126, 0);
        FUN_00205250();
    }
}
