#include "symbols.h"

extern int FUN_0018ade0(int a);
extern char *FUN_0018a010(void);

/* FUN_0015f0a0 0x15F0A0, 672 bytes */
int FUN_0015f0a0(Actor *p, short *q)
{
    unsigned int *w = (unsigned int *)(((char *)p) + 0x268);
    unsigned short t;
    unsigned short a;

    t = FUN_0018ade0(p->id);
    if (t & 0x2000) {
        if (t & 0x400) {
            p->flags498 &= 0xFBFFFFFF;
        } else {
            p->flags498 |= 0x04000000;
        }
    } else {
        p->flags498 &= 0xFBFFFFFF;
    }

    if (p->id & 0x300) {
        t = FUN_0018ade0(p->id);
        if (t & 0x20) {
            if (t & 4) {
                p->flags498 &= 0xFDFFFFFF;
            } else {
                p->flags498 |= 0x02000000;
            }
        } else {
            p->flags498 &= 0xFDFFFFFF;
        }
    } else if (p->id & 0x01E5BC00) {
        if (q[0x10] == 0) {
            p->flags498 &= 0xFDFFFFFF;
        } else if (!(p->flags498 & 0x02000000)) {
            if (!((unsigned short)FUN_0018ade0(*(int *)(FUN_0018a010() + 0xdc)) & 0x20)) {
                p->flags498 |= 0x02000000;
            }
        }
    } else {
        p->flags498 &= 0xFDFFFFFF;
    }

    if (p->id & 0x300) {
        a = FUN_0018ade0(p->id);
    } else if (p->id & 0x01E5BC00) {
        int s = (unsigned short)FUN_0018ade0(*(int *)(FUN_0018a010() + 0xdc));
        a = s | FUN_0018ade0(p->id);
    } else {
        a = 0;
    }

    w[2] &= ~0x3000;
    if ((p->flags498 & 0x04000000) && (a & 0x2000)) {
        w[2] |= 0x3000;
    } else if ((p->flags498 & 0x02000000) && (a & 0x20)) {
        w[2] |= 0x3000;
    } else if ((unsigned short)FUN_0018ade0(p->id) & 0x200) {
        if (g_9bda70 & 3) {
            w[2] |= 0x3000;
        }
    }
    return 0;
}
