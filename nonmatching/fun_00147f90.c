/* NON-MATCHING best attempt: best 99.4%: only reg alloc differs (flags word lw into a0 vs target v0; andi/srl temps swap). Tried local order, int* /char* /int return type, split masks, inline expr */
#include "symbols.h"

extern int FUN_0018a010(int p);
extern int math_compareOp(int a, int b, int op);
extern int FUN_00143850(char *p, unsigned short v);
extern char g_9bdca4[];

int FUN_00147f90(unsigned short *a, char *b)
{
    unsigned short v;
    unsigned int idx, side;
    unsigned int f = *(unsigned int *)(FUN_0018a010(*(int *)(b + 0xdc)) + 0xdc);
    v = a[0];
    if (math_compareOp(*(short *)(g_9bdca4 + ((f & 0xc) >> 2) * 0x248 + ((f & 0x30) >> 4) * 0x20), (short)a[1], a[2]) & 0xffff) {
        FUN_00143850(b, v);
    }
    return 3;
}
