#include "symbols.h"
#include "divcheck.h"

int FUN_00178990(int a, int *p, int d) {
    int x = a >> 16;
    int y = *p >> 16;
    if (x != y) {
        *p += ((x - y) << 16) / d;
        return 0;
    }
    *p = a;
    return 1;
}
