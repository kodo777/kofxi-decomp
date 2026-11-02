#include "symbols.h"
#include "menuctx.h"

/* FUN_00204050 0x204050, 208 bytes */

void FUN_00204050(void)
{
    MenuIn *p = &g_menuCtx->in;

    if (!(g_menuCtx->fA94 & 0x92400)) {
        if (p->f30 & 4) {
            if (p->f8c & 2)
                p->x = p->bx + p->dx * 2;
            else
                p->x = p->bx - p->dx * 2;
        }
        if (p->f31 & 4) {
            if (p->f8c & 1)
                p->y = p->by + p->dy * 2;
            else
                p->y = p->by - p->dy * 2;
        }
    }
    p->xo = p->x;
    p->yo = p->y;
}
