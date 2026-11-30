#include "symbols.h"

extern int FUN_0020a360(unsigned short *s);

/* net_compareWideStrings 0x3429B0, 144 bytes */
/* desc: Compares two 0xffff-terminated 16-bit strings and returns nonzero if they differ. */
int net_compareWideStrings(unsigned short *a, unsigned short *b)
{
    if (FUN_0020a360(a) != FUN_0020a360(b)) {
        return 1;
    }
    while (*a != 0xffff) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}
