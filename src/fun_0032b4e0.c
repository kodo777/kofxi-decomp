#include "symbols.h"

typedef struct { unsigned short idx; unsigned short val; } Sub32b4e0;

int FUN_0032b4e0(Sub32b4e0 *a, unsigned short *b) {
    b[a->idx + 0x121] -= a->val;
    return 2;
}
