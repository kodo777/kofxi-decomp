/* NON-MATCHING best attempt: best 83.5%: varargs fn. NEW: '#pragma push / opt_propagation off / pop' around the fn keeps int n=2 unfolded -> target's li v1,2/slti runtime va_start test now matches (79.8 -> 83.5%); side effect: a1 (address-taken by __builtin_next_arg) is spilled sd a1,0x50(sp) and reloaded lw instead of target's dsll32/dsra32 in-register, plus s1=0 scheduled earlier. __builtin_args_info(0) and (a1) both ICE CodeGen.c 897 (inline or via local). Next: keep pragma, try int a1 / a copy of a1 for the calls, or other opt_* pragmas instead of propagation */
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
#pragma push
#pragma opt_propagation off
Ret *FUN_0015c870(unsigned short a0, long a1, ...)
{
    Ret *r = 0;
    int n = 2;
    unsigned short op = (unsigned short)(a0 & 0xff00);
    unsigned short id = a0 & 0xff;
    char *ap = (char *)__builtin_next_arg(a1) - (n >= 8 ? 0 : (8 - n) * 8);
    unsigned short o2 = op;

    if (o2 & 0x1000) {
        a0 = (unsigned short)(a0 & 0xefff);
        FUN_0015c7c0(a0, (int)a1, *(short *)ap, *(short *)(ap + 8));
    } else if ((o2 & 0x100) == 0x100) {
        r = g_35e940[id]((unsigned char)id, (int)a1, ap);
    } else {
        Ret *o = (Ret *)(int)a1;
        Obj2 *p = ((Ret *)(int)a1)->p;
        if (id < 0xe0) {
            if (o2 & 0x800) p->f59c |= 4;
            if (id < 0x60) r = g_35ea20[id]((unsigned char)id, (int)a1, ap);
            p->f59c &= 0xfb;
        } else {
            unsigned short k = id - 0xe0;
            r = g_360c50[p->f_ea][k]((unsigned char)k, (int)a1, ap);
        }
    }
    if (r) r->p->f60a = a0;
    return r;
}
#pragma pop
