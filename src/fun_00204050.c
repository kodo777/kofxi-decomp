#include "symbols.h"

/* FUN_00204050 0x204050, 208 bytes */
typedef struct {
    short x;
    short y;
    char pad4[0xa - 4];
    short pad_a;
    short pad_c;
    short xo;
    short yo;
    char pad12[0x30 - 0x12];
    unsigned char f30;
    unsigned char f31;
    char pad32[0x3c - 0x32];
    short bx;
    short by;
    int dx;
    int dy;
    char pad48[0x8c - 0x48];
    unsigned char f8c;
} In204050;

typedef struct {
    char pad0[0x824];
    In204050 in;
    char pad_after[0xa94 - 0x824 - sizeof(In204050)];
    unsigned int fA94;
} S204050;

extern S204050 *g_1c09bf8; /* 0x1C09BF8 */

void FUN_00204050(void)
{
    In204050 *p = &g_1c09bf8->in;

    if (!(g_1c09bf8->fA94 & 0x92400)) {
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
