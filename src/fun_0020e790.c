#include "symbols.h"

extern void FUN_0020e6f0(int a, unsigned short *b, int c);

void FUN_0020e790(int a, unsigned short *p, int c) {
    while (*p != 0xffff) {
        FUN_0020e6f0(a, p, c);
        p += 8;
    }
}
