#include "symbols.h"

typedef struct Obj181a20 {
    char pad0[0x8c];
    unsigned char f8c;
    char pad1[0x49c - 0x8d];
    unsigned int f49c;
    char pad1b[0x51c - 0x4a0];
    struct Obj181a20 *p51c;
    char pad2[0x530 - 0x520];
    unsigned int f530;
} Obj181a20;

/* FUN_00181a20 0x181A20, 160 bytes */
int FUN_00181a20(Obj181a20 *a)
{
    Obj181a20 *b;
    if (a->f530 & 0x100000) {
        b = a->p51c;
        if (b != 0 && (b->f49c & 0x20000)) {
            if (a->f8c & 2)
                a->f8c &= 0xfd;
            else
                a->f8c |= 2;
            if (b->f8c & 2)
                b->f8c &= 0xfd;
            else
                b->f8c |= 2;
            b->f49c &= 0xfffdffff;
        }
    }
    return -1;
}
