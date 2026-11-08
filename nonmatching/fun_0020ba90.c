/* NON-MATCHING best attempt: best 94.3%: loop/structure right; saved-reg assignment differs (target p3->s2,e->s1,p2->s0; ours p2->s2,p3->s1,e->s0) and extra 'andi v0,v1,0xffff' before flags&1; tried int/short/long params, while vs do-while, flags local, shared a[3] local */
#include "symbols.h"

typedef struct { unsigned short a[5]; unsigned short flags; } Ent12b;

extern void FUN_0020a6f0(int, int, int, int, int, int, int, int, int, int, int);

/* FUN_0020ba90 0x20BA90, 240 bytes */
void FUN_0020ba90(int x, int y, int p2, int p3, Ent12b *e)
{
    unsigned short f;
    unsigned short w = e->a[3];
    FUN_0020a6f0(x, y, w, e->a[4], p2, e->a[0], e->a[1], e->a[2], w, e->a[4], p3);
    f = e->flags;
    if (f != 0) {
        do {
            if (f & 1)
                x += e->a[3];
            else
                y += e->a[4];
            e++;
            FUN_0020a6f0(x, y, e->a[3], e->a[4], p2, e->a[0], e->a[1], e->a[2], e->a[3], e->a[4], p3);
            f = e->flags;
        } while (f != 0);
    }
}
