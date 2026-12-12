#include "symbols.h"

void save_computeChecksums(unsigned char *p) {
    int i, j;
    unsigned char sum;
    unsigned char *s = p + 4;
    for (i = 0; i < 4; i++) {
        sum = 0;
        for (j = 0; j < 42349; j++) {
            sum += *s++;
        }
        *p++ = sum;
    }
}
