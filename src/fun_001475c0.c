#include "symbols.h"

extern int math_compareOp(int a, int b, int op);
extern void FUN_00143850(void *p, int v);

typedef struct {
    short v[16];
} Row;

typedef struct {
    Row r[3];
    char pad[0x248 - 3 * 32];
} Grp;

extern Grp g_9bdca4[];

typedef struct {
    char pad[0xdc];
    unsigned int flags;
} S;

int FUN_001475c0(unsigned short *a, S *b)
{
    int v = a[0];
    unsigned int f = b->flags;
    unsigned int g = (f & 0xc) >> 2;
    unsigned int r = (f & 0x30) >> 4;
    if ((unsigned short)math_compareOp(*(short *)((char *)&g_9bdca4[g] + (r << 5)), (short)a[1], a[2])) {
        FUN_00143850(b, v);
    }
    return 3;
}
