#include "symbols.h"

/* actor_checkCommandMoves 0x165A20, 208 bytes */
/* desc: Runs actor_tryCommandMoves on the command lists suited to the actor's current mode and returns the started move, or -1. */
short actor_checkCommandMoves(char *a)
{
    int r;
    unsigned char b;

    if (*(int *)(a + 0x49c) & 0x08000100) {
        return -1;
    }
    if (*(int *)(a + 0x494) & 1) {
        return -1;
    }
    *(unsigned short *)(a + 0x288) = 0xffff;
    b = 0;
    if (*(int *)(a + 0x490) & 0x2000) {
        b = 1;
    }
    r = -1;
    if (*(unsigned char *)(a + 0x281) & 0x10) {
        r = actor_tryCommandMoves(a, (unsigned char)(b + 2));
    }
    if (r == -1) {
        r = actor_tryCommandMoves(a, b);
    }
    if (r < 0) {
        r = -1;
    }
    return r;
}
