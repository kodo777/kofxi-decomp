#include "symbols.h"

extern int FUN_00164c60();

/* FUN_001895c0 0x1895C0, 144 bytes */
int FUN_001895c0(void *arg0)
{
    unsigned int f = *(unsigned int *)((char *)arg0 + 0x48c);
    if (f & 0xfe0) {
        return -1;
    }
    if (f & 0x380000) {
        return -1;
    }
    if (*(unsigned int *)((char *)arg0 + 0x490) & 0x2000) {
        return -1;
    }
    if (*(short *)((char *)arg0 + 0x500) != 0) {
        return -1;
    }
    if (*(short *)((char *)arg0 + 0x4fe) != 0) {
        return -1;
    }
    if (FUN_00164c60(arg0, 8, 0) != 0) {
        return 8;
    } else {
        return -1;
    }
}
