#include "symbols.h"

extern char s_362bc0[];
extern int FUN_001684e0(int, char *, int, int);
extern void actor_setColorEffect(int, int, int);

/* FUN_00169ed0 0x169ED0, 144 bytes */
unsigned short FUN_00169ed0(int a0)
{
    unsigned short r = 0xffff;
    if (*(unsigned int *)(a0 + 0x490) & 2) {
        unsigned int v = FUN_001684e0(a0, s_362bc0, 5, 0);
        r = v;
        if (r != 0xffff && (((v >> 16) & 0xffff) & -32771L)) {
            actor_setColorEffect(a0, 4, 8);
        }
    }
    return r;
}
