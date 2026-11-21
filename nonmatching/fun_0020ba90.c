/* NON-MATCHING best attempt: best 94.3%: saved-reg order (target p2->s0,e->s1,p3->s2) and target's extra 'andi v1,0xffff' before flags&1 plus v0->a2 copy of a[3] in first call; retry 20261121 also tried: no flags local (while(e->flags) twice), static inline draw helper with u16 w/h params, local copy int c=p2 (all byte-identical output to the old attempt, copy-propagated away); next: permuter, or flags as bitfield/int field with explicit (u16) cast */
#include "symbols.h"

typedef struct { unsigned short a[5]; unsigned short flags; } Ent12b;

extern void FUN_0020a6f0(int, int, int, int, int, int, int, int, int, int, int);

static inline void draw1(int x, int y, unsigned short w, unsigned short h, int p2, Ent12b *e, int p3)
{
    FUN_0020a6f0(x, y, w, h, p2, e->a[0], e->a[1], e->a[2], w, h, p3);
}

/* FUN_0020ba90 0x20BA90, 240 bytes */
void FUN_0020ba90(int x, int y, int p2, int p3, Ent12b *e)
{
    int c = p2;
    draw1(x, y, e->a[3], e->a[4], c, e, p3);
    while (e->flags != 0) {
        if (e->flags & 1)
            x += e->a[3];
        else
            y += e->a[4];
        e++;
        draw1(x, y, e->a[3], e->a[4], c, e, p3);
    }
}
