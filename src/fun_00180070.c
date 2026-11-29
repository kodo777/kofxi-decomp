#include "symbols.h"

/* FUN_00180070 0x180070, 96 bytes */
void FUN_00180070(Actor *p)
{
    p->i530 = 0;
    p->i538 &= 0xF0000;
    p->h534 = 0;
    if (p->flags494 & 0x80) {
        p->h582 = 0;
        p->b4f0 &= 0xBF;
        p->flags494 &= ~0x100;
        p->h4ba = 0xF0;
    }
}
