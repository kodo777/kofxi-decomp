#include "symbols.h"

/* practice_findOptionIndex 0x336E50, 80 bytes */
/* desc: Returns the index of a value in a 0xFF-terminated option list, or zero if absent. */
unsigned char practice_findOptionIndex(unsigned char *p, unsigned char c)
{
    unsigned char i = 0;
    while (*p != 0xFF) {
        if (*p == c) {
            return i;
        }
        p++;
        i++;
    }
    return 0;
}
