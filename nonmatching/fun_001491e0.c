/* NON-MATCHING best attempt: best 99.7 pct: only reg alloc differs, lo and t swapped between a2 and a0; tried decl orders, inline v, if-chain, case order */
#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_00142270(int p);
extern void obj_clearFlagHandlers(int p, unsigned int v);

int FUN_001491e0(unsigned short *a, char *b)
{
    unsigned short t = a[2];
    unsigned int lo = a[0];
    unsigned int hi = a[1];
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
