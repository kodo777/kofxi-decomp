/* NON-MATCHING best attempt: no gain beyond 97.2%: changing FUN_0015c7c0 prototype first arg to int/uint, param uint/int variants, branch mask expression/local temp variants and 25 pragma on/off sweeps do not reorder the 0x1000 branch (target andi efff then s2 ffff + move a0; ours pre-mask ffff then efff + call mask). */
/* NON-MATCHING best attempt: no new gain: mask/cast/temp and parameter type variants stay at 97.2% or fall below 95%. */
/* NON-MATCHING best attempt: best 97.2%: (o2&0x100)==0x100 if/else -> 'else switch (o2 & 0x100) { case 0x100: ...; break; default: ... }' fixes the beql/b layout (94.1 -> 97.2%, same length). Left: only the 0x1000 branch: target andi v0,s2,0xefff; andi s2,v0,0xffff; move a0,s2 (mask after the and, no mask at the call); ours andi 0xffff then 0xefff, andi a0,s2,0xffff. Tried (no change or worse): a0 &= 0xefff, a0 &= ~0x1000, callee first param int/unsigned short (same), short (sign-extend, worse), int/unsigned int a0 param (gives efff-then-ffff + move a0 but sign-extends elsewhere, worse), local copy of a u16 param (worse), assignment inside the call arg (worse). Next idea: int a0 param with the other uses cast so the int extension disappears */
/* this attempt keeps its own declaration of FUN_0015c870 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0015c870 FUN_0015c870_symbols_h
#include "symbols.h"
#undef FUN_0015c870

typedef struct Obj2 { char pad[0xea]; unsigned short f_ea; char pad2[0x59c-0xec]; unsigned char f59c; char pad3[0x60a-0x59d]; unsigned short f60a; } Obj2;
typedef struct Ret { char pad[0x10]; Obj2 *p; } Ret;
typedef Ret *(*HandlerFn)(int, int, char *);

extern HandlerFn g_35e940[];
extern HandlerFn g_35ea20[];
extern HandlerFn *g_360c50[];
extern Ret *FUN_0015c7c0(unsigned short, int, short, short);

/* FUN_0015c870 0x15C870, 464 bytes */
Ret *FUN_0015c870(unsigned short a0, long a1, ...)
{
    Ret *r = 0;
    unsigned short op = (unsigned short)(a0 & 0xff00);
    unsigned short id = a0 & 0xff;
    char *ap = (char *)__builtin_next_arg(a0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    unsigned short o2 = op;

    if (o2 & 0x1000) {
        a0 = (unsigned short)(a0 & 0xefff);
        FUN_0015c7c0(a0, (int)a1, *(short *)ap, *(short *)(ap + 8));
    } else switch (o2 & 0x100) {
    case 0x100:
        r = g_35e940[id]((unsigned char)id, (int)a1, ap);
        break;
    default: {
        Obj2 *p = ((Ret *)(int)a1)->p;
        if (id < 0xe0) {
            if (o2 & 0x800) p->f59c |= 4;
            if (id < 0x60) r = g_35ea20[id]((unsigned char)id, (int)a1, ap);
            p->f59c &= 0xfb;
        } else {
            unsigned short k = id - 0xe0;
            r = g_360c50[p->f_ea][k]((unsigned char)k, (int)a1, ap);
        }
        break;
    }
    }
    if (r) r->p->f60a = a0;
    return r;
}
