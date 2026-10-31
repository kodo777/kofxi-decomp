#include "symbols.h"

int FUN_001944e0(unsigned char *a, unsigned char *b, char *c) {
    if (a[36] == b[38] && a[37] == b[39]) {
        if ((int)a[1] > (int)b[1]) {
            a[0] = 0;
            return 1;
        }
        if ((int)a[1] < (int)b[1]) {
            b[0] = 0;
            return 0;
        }
        if (a[1] == b[1]) {
            a[0] = 0;
            b[0] = 0;
            return 1;
        }
        return 0;
    }
    *c = 0;
    return 0;
}
