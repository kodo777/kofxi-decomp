#include "symbols.h"

/* net_compareName32 0x343020, 96 bytes */
/* desc: Compares two NUL-terminated strings up to 32 bytes, returning 0 if equal and 1 otherwise. */
int net_compareName32(unsigned char *a, unsigned char *b)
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
