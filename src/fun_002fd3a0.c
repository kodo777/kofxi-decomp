#include "symbols.h"

/* save_verifyChecksums 0x2FD3A0, 256 bytes */
int save_verifyChecksums(unsigned char *p) {
    int i, j;
    unsigned char sum;
    unsigned char *s = p + 4;
    for (i = 0; i < 4; i++) {
        sum = 0;
        for (j = 0; j < 42349; j++) {
            sum += *s++;
        }
        if (*p++ != sum) {
            return 0;
        }
    }
    return 1;
}
