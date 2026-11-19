/* NON-MATCHING best attempt: best 97.5%: only diff li a1,1 daddiu (target) vs addiu. Parked retry also tried (all addiu, 97.5%): long long, unsigned long, unsigned int with a=(unsigned char)1, a copied from a u8 local b=1 (constant folded); short local adds dsll32/dsra32 (worse); u8 local still daddiu+2 andi (90.6%). daddiu seems tied to a u8-typed variable at the join; next: u8 flag whose test avoids zero-extension (e.g. u8 inline returning the whole tail, init kept before NULL test) */
#include "symbols.h"

/* FUN_00181e10 0x181E10, 96 bytes */
typedef struct Sub181 {
    char pad0[0x1C];
    int f1C;
    char pad20[0x490 - 0x20];
    unsigned int f490;
} Sub181;

typedef struct Obj181 {
    char pad0[0x51C];
    Sub181 *sub;
    char pad520[0x530 - 0x520];
    unsigned int flags;
} Obj181;

int FUN_00181e10(Obj181 *o)
{
    Sub181 *s;
    unsigned long a = 0;
    o->flags |= 0x20000;
    s = o->sub;
    if (s == 0) {
        return 1;
    }
    if (s->f1C < 0) {
        a = 1;
    }
    if (a != 0 && !(s->f490 & 0x2000)) {
        return 1;
    }
    return 0;
}
