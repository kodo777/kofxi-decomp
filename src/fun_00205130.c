#include "symbols.h"

int FUN_00205130(int a, int b) {
    int r = b + a * 16;
    int m = a % 2;
    if (m != 0) {
        if (b < 8) r -= 8;
    } else {
        if (b > 7) r += 8;
    }
    return r;
}
