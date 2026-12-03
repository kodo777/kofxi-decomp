#include "symbols.h"

typedef struct XEnt {
    short x0, y2;
    char pad04[0xa - 4];
    short xa, yc;
    char pad0e[0x12 - 0xe];
    short x12, y14;
    char pad16[2];
    int i18;
    char pad1c[4];
    int i20;
    char pad24[4];
    int i28, i2c;
    unsigned char b30, b31;
    char pad32[0x3c - 0x32];
    short x3c, y3e;
    int i40, i44;
    char pad48[0xec - 0x48];
    unsigned short hec;
    char pad_ee[0xf2 - 0xee];
    short hf2;
    char pad_f4[0x204 - 0xf4];
    unsigned char b204;
    char pad205[0x268 - 0x205];
    int a268[2];
    unsigned int i270;
    char pad274[0x494 - 0x274];
    unsigned int i494;
    char pad498[0x50c - 0x498];
    short h50c;
    char pad50e[0x530 - 0x50e];
    unsigned int i530;
    unsigned short h534;
    char pad536[2];
    unsigned int i538;
} XEnt;
typedef struct XRec { XEnt *a; XEnt *s2; XEnt *s1; int p0c, p10; unsigned short flags; char pad16[2]; } XRec;
typedef struct XBlk { char pad[0x78]; struct { int pad[4]; int i10; } *p[3]; char pad84[0x248 - 0x84]; } XBlk;
extern void actor_resetContactState(XEnt *);
extern int actor_isAnimNewFrame(void *);
extern void actor_flipLinkedPairFacing(int);

/* desc: Walks the table of linked actor records and copies positions and facing between the paired actors. */
void actor_updateLinkedPairs(void)
{
    int i, j;
    XRec *r;
    for (i = 0; i < g_9bb858; i++) {
        XEnt *v, *s2, *s1;
        r = (XRec *)&g_9bb860[i];
        v = r->a;
        s2 = r->s2;
        s1 = r->s1;
        if ((r->flags & 1) && s1) {
            s1->y3e = 0x2a0;
            s1->y2 = 0x2a0;
        }
        if ((r->flags & 2) && s2) {
            s2->y3e = 0x2a0;
            s2->y2 = 0x2a0;
        }
        if (!(r->flags & 0x40)) {
            if ((r->flags & 0x10) && (!(r->flags & 4) || (r->flags & 0x400)) && s2 && v) {
                s2->x3c = v->x0 + s2->i28;
                s2->y3e = v->y2 + s2->i2c;
                s2->x0 = v->x0 + s2->i28;
                s2->y2 = v->y2 + s2->i2c;
                s2->x12 = v->x0 + s2->i28;
                s2->y14 = v->y2 + s2->i2c;
                s2->xa = v->x0 + s2->i28;
                s2->yc = v->y2 + s2->i2c;
                r->flags &= ~0x10;
            }
            if ((r->flags & 0x20) && !(r->flags & 8) && s2 && v) {
                v->x3c = s2->x0 + s2->i28;
                v->y3e = s2->y2 + s2->i2c;
                v->x0 = s2->x0 + s2->i28;
                v->y2 = s2->y2 + s2->i2c;
                v->x12 = s2->x0 + s2->i28;
                v->y14 = s2->y2 + s2->i2c;
                v->xa = s2->x0 + s2->i28;
                v->yc = s2->y2 + s2->i2c;
                v->b30 |= s2->b30 & 0xc;
                v->b30 |= s2->b30 & 0xc;
                r->flags &= ~0x20;
            }
            if ((r->flags & 4) && s2 && s1 && (!(s2->i270 & 0x92400) || (r->flags & 0x400))) {
                if (s1->i494 & 1) {
                    s2->hf2 = 0x142;
                    s2->h50c = 0x142;
                    if (s2->hec == 0x142)
                        s2->h534 &= ~0xc;
                    actor_clearLinkedPairs();
                    actor_resetContactState(s2);
                } else {
                    s2->x3c = s1->x0;
                    s2->y3e = s1->y2;
                    s2->x0 = s1->x0;
                    s2->y2 = s1->y2;
                    s2->x12 = s1->x0;
                    s2->y14 = s1->y2;
                    s2->xa = s1->x0;
                    s2->yc = s1->y2;
                    s2->i270 &= 0xfff6dbff;
                }
            }
            if ((r->flags & 8) && s2 && s1 && (!(s1->i270 & 0x92400) || (r->flags & 0x400))) {
                if (s1->i494 & 1) {
                    s2->hf2 = 0x142;
                    s2->h50c = 0x142;
                    if (s2->hec == 0x142)
                        s2->h534 &= ~0xc;
                    actor_clearLinkedPairs();
                    actor_resetContactState(s2);
                } else {
                    s1->x3c = s2->x0;
                    s1->y3e = s2->y2;
                    s1->x0 = s2->x0;
                    s1->y2 = s2->y2;
                    s1->x12 = s2->x0;
                    s1->y14 = s2->y2;
                    s1->xa = s2->x0;
                    s1->yc = s2->y2;
                    s1->b30 |= s2->b30 & 0xc;
                    s1->b31 |= s2->b31 & 0xc;
                    if (actor_isAnimNewFrame(s2->a268)) {
                        s1->i40 = s2->i40;
                        s1->i44 = -s2->i44;
                        s2->i40 = 0;
                        s2->i44 = 0;
                    }
                }
            }
        }
        if (s2) {
            if (s2->i530 & 0xc0) {
                s2->i18 = 0;
                s2->i20 = 0;
            }
            if (s2->i494 & 0x100) {
                s2->b204 = 10;
            } else if (s2->i494 & 0x20) {
                s2->b204 = 26;
            } else {
                switch ((s2->i538 & 0xf0000) >> 16) {
                case 0: s2->b204 = 0xa0; break;
                case 1: s2->b204 = 0xa1; break;
                case 2: s2->b204 = 0xa2; s2->i494 |= 8; break;
                case 3: s2->b204 = 0xa3; s2->i494 |= 8; break;
                case 4: s2->b204 = 0xa4; break;
                case 5: s2->b204 = 0xa5; break;
                case 6: s2->b204 = 0xa6; s2->i494 |= 0x10; break;
                case 7: s2->b204 = 0xa7; s2->i494 |= 0x10; break;
                case 8: s2->b204 = 0xa1; break;
                default: s2->b204 = 0xa9; break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++)
        for (j = 0; j < 3; j++)
            if (g_sides[i].memberPtr[j])
                actor_flipLinkedPairFacing(g_sides[i].memberPtr[j][4]);
}
