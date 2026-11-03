#include "symbols.h"

extern int math_compareOp(int a, int b, int op);
extern void FUN_00143850(void *p, int v);

typedef struct {
    char pad[0x242];
    unsigned short arr[1];
} S;

/* FUN_0032b510 0x32B510, 112 bytes */
int FUN_0032b510(unsigned short *a, S *b)
{
    int v = a[0];
    if ((unsigned short)math_compareOp(b->arr[a[1]], a[2], a[3])) {
        FUN_00143850(b, v);
    }
    return 4;
}
