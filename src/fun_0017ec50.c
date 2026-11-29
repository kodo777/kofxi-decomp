#include "symbols.h"

extern void FUN_0017e980(unsigned char *p);
extern void actor_resetContactState(unsigned char *p);

/* FUN_0017ec50 0x17EC50, 64 bytes */
void FUN_0017ec50(unsigned char *p)
{
    FUN_0017e980(p);
    actor_resetContactState(p);
    p[0x8c] &= 0x3f;
}
