#include "symbols.h"

extern int FUN_002076f0(int c);

/* FUN_00205860 0x205860, 256 bytes */
int FUN_00205860(int a, int b)
{
    int i;
    unsigned char *p;

    if (a == b) {
        return b;
    }
    if (!(b < 33)) {
        int fwd = 0;
        if (a < b) {
            fwd = a != 0;
        }
        if (fwd) {
            i = b - 32;
            b = 0;
            p = g_3998d0 + i;
            while (i < 15 && *p != 0) {
                if (FUN_002076f0(*p & 0xff) != 0) {
                    b = i + 32;
                    break;
                }
                p++;
                i++;
            }
        } else {
            unsigned char *q;
            int j = b - 32;
            b = 32;
            if (j >= 0) {
                q = g_3998d0 + j;
                do {
                    int r = !(FUN_002076f0(*q) != 0);
                    if (!r) {
                        b = j + 32;
                        break;
                    }
                    j--;
                    q--;
                } while (j >= 0);
            }
        }
    }
    return b;
}
