#include "symbols.h"

/* FUN_00343020 0x343020, 96 bytes */
int FUN_00343020(unsigned char *a, unsigned char *b)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (*a++ != *b++) {
            return 1;
        }
        if (*a == 0 && *b == 0) {
            return 0;
        }
    }
    return 0;
}
