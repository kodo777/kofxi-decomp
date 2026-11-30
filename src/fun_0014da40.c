#include "symbols.h"

typedef struct { char pad[0x48c]; unsigned flags; } F48C;

/* snd_resolveSeByActorFlags 0x14DA40, 112 bytes */
/* desc: Chooses a group 1 sound code from the flag bits of the actor. */
long snd_resolveSeByActorFlags(long a, F48C **p)
{
    unsigned f = (*p)->flags;
    unsigned char v = 0x21;
    if (f & 0x80) {
        v = 0x21;
    } else if (f & 0x100) {
        v = 0x20;
    } else if (f & 0x200) {
        v = 0x21;
    } else if (f & 0x400) {
        v = 0x22;
    } else if (f & 0x800) {
        v = 0x21;
    }
    return (a & ~0xFFF) | ((long)v | 0x100);
}
