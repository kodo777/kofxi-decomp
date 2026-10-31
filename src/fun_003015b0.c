#include "symbols.h"

/* FUN_003015b0 0x3015B0, 80 bytes */
int FUN_003015b0(unsigned char *a, unsigned char *b, int n)
{
    while (n-- != 0) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}
