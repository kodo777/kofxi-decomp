/* NON-MATCHING best attempt: best 97.5%: only diff li a1,1 daddiu (target) vs addiu; retry tried: u8 local (daddiu but adds andi a1,0xff x2, 90.6%); u8-returning static inline helper (daddiu, no andi, but flag init moves after the NULL check and bnez->bnezl, 87.9%; passing a=0 in as param same). Next: keep u8 inline idea but force init before NULL test */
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
    unsigned int a = 0;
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
