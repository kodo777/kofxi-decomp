#include "symbols.h"

typedef struct { unsigned short idx; unsigned short val; } Sub32b4e0;

/* desc: Script opcode that subtracts a value from one of the object's script variables. */
int obj_scriptOpSubVar(Sub32b4e0 *a, unsigned short *b) {
    b[a->idx + 0x121] -= a->val;
    return 2;
}
