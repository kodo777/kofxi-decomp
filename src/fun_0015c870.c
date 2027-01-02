/* symbols.h's declaration of fx_runCommand is renamed out of the way: this unit needs its own (long first parameter, varargs).
 * fx_deferCommand must stay unprototyped here: with a prototype a1's sign extension is scheduled before the a0 move. */
#define fx_runCommand FUN_0015c870_symbols_h
#include "symbols.h"
#include "port.h"
#undef fx_runCommand

typedef struct Obj2 { char pad[0xea]; unsigned short f_ea; char pad2[0x59c-0xec]; unsigned char f59c; char pad3[0x60a-0x59d]; unsigned short f60a; } Obj2;
typedef struct Ret { char pad[0x10]; Obj2 *p; } Ret;
typedef Ret *(*HandlerFn)(int, Ret *, char *);

extern HandlerFn g_35e940[];
extern HandlerFn g_35ea20[];
extern HandlerFn *g_360c50[];
extern void fx_deferCommand();   /* K&R-style, as its definition (0x15C7C0) */

/* fx_runCommand 0x15C870, 464 bytes */
/* port: callers pass a 32-bit event code through `int f();` */
/* desc: Runs an effect command by calling its handler from the shared, side or character table, or defers it when bit 0x1000 is
 * set. */
Ret *fx_runCommand(PORT_REGW(long) a0, Ret *a1, ...)
{
    Ret *r = 0;
    unsigned short op = (unsigned short)((unsigned short)a0 & 0xff00);
    unsigned short id = a0 & 0xff;
    char *ap = PORT_VA_PTR(a1);
    unsigned short o2 = op;

    if (o2 & 0x1000) {
        a0 = (unsigned short)(a0 & 0xefff);
        fx_deferCommand(a0, a1, *(short *)ap, *(short *)(ap + 8));
    } else switch (o2 & 0x100) {
    case 0x100:
        r = g_35e940[id]((unsigned char)id, a1, ap);
        break;
    default: {
        Obj2 *p = a1->p;
        if (id < 0xe0) {
            if (o2 & 0x800) p->f59c |= 4;
            if (id < 0x60) r = g_35ea20[id]((unsigned char)id, a1, ap);
            p->f59c &= 0xfb;
        } else {
            unsigned short k = id - 0xe0;
            r = g_360c50[p->f_ea][k]((unsigned char)k, a1, ap);
        }
        break;
    }
    }
    if (r) r->p->f60a = a0;
    return r;
}
