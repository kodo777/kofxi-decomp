#include "symbols.h"

/* save_bytesDiffer 0x3015B0, 80 bytes */
/* desc: Compares two byte ranges and returns 1 if they differ, used to detect changed save data. */
int save_bytesDiffer(unsigned char *a, unsigned char *b, int n)
{
    while (n-- != 0) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}
