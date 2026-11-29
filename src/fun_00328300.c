#include "symbols.h"

/* director_ctrlOpWait 0x328300, 48 bytes */
/* desc: Control opcode that holds the script for the given number of frames. */
int director_ctrlOpWait(unsigned short *a, unsigned short *b)
{
    b[7] = b[7] + 1;
    if (b[7] >= *a) {
        b[7] = 0;
        return 0x401;
    }
    return 0x101;
}
