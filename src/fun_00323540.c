#include "symbols.h"

typedef struct S3235a { int f0; char f4; char pad[7]; unsigned short fC; unsigned short fE; short pad2; unsigned short f12; } S3235a;
typedef struct S3235b { unsigned short f0; unsigned short f2; } S3235b;
typedef struct S3235c { char pad[0xC]; unsigned short fC; } S3235c;
typedef struct S3235d { int f0; int f4; int f8; int fC; S3235c *f10; } S3235d;

extern S3235d *director_getCtrlSlot(int a, int b);
extern S3235b **director_getSpriteSlot(int a, int b);

/* director_setCtrlTask 0x323540, 176 bytes */
/* desc: Stores a control task in its control slot and kills the task and sprites that previously occupied it. */
int director_setCtrlTask(int a, int b, int c)
{
    S3235a *p = (S3235a *)director_getCtrlSlot(a, c);
    S3235b **q = director_getSpriteSlot(a, c);
    S3235d *old = *(S3235d **)p;
    S3235b *r;
    p->f0 = b;
    p->f4 = 0;
    r = *q;
    p->fC = r->f0;
    p->fE = r->f2;
    p->f12 = 0;
    if (old != 0) {
        S3235c *t = old->f10;
        t->fC |= 0x40;
        director_killCtrlSprites(a, c);
        return -1;
    }
    return 0;
}
