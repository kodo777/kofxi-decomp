#include "symbols.h"

typedef struct {
    char pad[0x242];
    unsigned short arr[1];
} S;

extern S *FUN_001559f0(int a);
extern int math_compareOp(int a, int b, int op);
extern void FUN_00143850(void *p, int v);

/* FUN_0032b730 0x32B730, 144 bytes */
int FUN_0032b730(unsigned short *a, void *b, int c)
{
    int v = a[0];
    unsigned short i = a[1];
    unsigned short x = a[2];
    unsigned short y = a[3];
    S *s = FUN_001559f0(c);
    if (math_compareOp(s->arr[i], x, y) & 0xffff) {
        FUN_00143850(b, v);
    }
    return 4;
}
