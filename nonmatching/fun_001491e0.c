/* NON-MATCHING best attempt: best 99.7%: only reg alloc: target lo=a2 hi=a1 t=a0, ours lo=a0 t=a2 (statement order t/lo/hi or lo/hi/t gives the same 99.7); v=a[0]|a[1]<<16 one-expr or t after v drops to 95% (t load moves after sll, andi lost with int t); also tried decl orders, inline v, if-chain, case order. Permuter candidate */
#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_00142270(int p);
extern void obj_clearFlagHandlers(int p, unsigned int v);

int FUN_001491e0(unsigned short *a, char *b)
{
    unsigned int lo = a[0];
    unsigned int hi = a[1];
    unsigned short t = a[2];
    unsigned int v = lo | (hi << 16);
    int p;

    if (*(unsigned char *)(b + 1080) & 2) {
        switch (t) {
        case 0:
            p = (int)b;
            break;
        case 1:
            p = FUN_0018a010(*(int *)(b + 220));
            break;
        }
        if (*(int *)(b + 220) & 0x1e03c00) {
            obj_clearFlagHandlers(FUN_00142270(p), v);
        } else {
            obj_clearFlagHandlers(p, v);
        }
    }
    return 3;
}
