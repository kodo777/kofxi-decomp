#include "symbols.h"

typedef struct {
    unsigned short w0, w2, w4, w6, w8, wA, wC, wE, w10, w12, w14, w16, w18, w1A, w1C;
    unsigned char b1E, b1F, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29;
} Rec165;

typedef struct {
    unsigned short a0;
    unsigned char b2;
    unsigned char pad3;
    unsigned short a4, a6, a8, aA, aC, aE, a10, a12, a14;
} Src165;

extern unsigned short *actor_getCharParamTable(unsigned char a, unsigned char b);
extern unsigned short *actor_getCharBattleTableEntry(int a, int b, unsigned char c);
extern short actor_getCharHitValue(int a, int b, unsigned char c);

/* actor_loadCharCmdEntry 0x165F70, 720 bytes */
/* desc: Unpacks one 22-byte command record from the character's parameter table 4 and returns the record count, or 0 if out of
 * range. */
unsigned short actor_loadCharCmdEntry(int a, int idx, Rec165 *o)
{
    unsigned short *tbl = actor_getCharParamTable(a, 4);
    unsigned short n = *tbl;
    char *base = (char *)(tbl + 1);
    if (idx < n) {
        Src165 *s = (Src165 *)(base + idx * 22);
        signed char c;
        unsigned short v0, t4, t6, t8, tA, tC, tE, t10, t12, t14;
        o->wE = 0;
        v0 = s->a0;
        o->w4 = s->b2;
        t4 = s->a4;
        o->wA = (t4 >> 8) & 0xff;
        o->b24 = (t4 >> 4) & 0xf;
        o->wC = (t4 >> 2) & 3;
        o->b21 = t4 & 3;
        t6 = s->a6;
        if (t6 & 0x4000) o->wE |= 0x100;
        o->b22 = (t6 >> 5) & 0x1f;
        if (t6 & 0x2000) o->b22 |= 0x80;
        if (t6 & 0x800) o->b22 |= 0x40;
        o->b23 = t6 & 0x1f;
        if (t6 & 0x1000) o->b23 |= 0x80;
        if (t6 & 0x400) o->b23 |= 0x40;
        t8 = s->a8;
        o->b1E = t8 >> 8;
        o->wE |= t8 & 0xff;
        tA = s->aA;
        o->w8 = tA & 0x3f00;
        o->w6 = ((tA & 0x3f) << 8) | o->w8;
        tC = s->aC;
        o->w12 = tC & 0x1fff;
        o->b20 = (tC >> 13) & 7;
        tE = s->aE;
        o->b26 = (tE >> 12) & 3;
        o->b27 = tE >> 8;
        o->w14 = (tE & 0xff) * 2;
        t10 = s->a10;
        o->w18 = ((t10 >> 8) & 0xff) * 2;
        o->w16 = (t10 & 0xff) * 2;
        o->b28 = 0;
        t12 = s->a12;
        o->b29 = (t12 >> 12) & 0xf;
        o->w1C = t12 & 0xfff;
        t14 = s->a14;
        o->b1F = t14 >> 8;
        if (t14 & 0x80) o->wE |= 0x200;
        c = t14 & 0x1f;
        o->b25 = c;
        if (c & 0x10) o->b25 = c | -16;
        switch (o->b21) {
        case 0:
        case 2:
            o->w0 = v0;
            o->w2 = 0xffff;
            break;
        case 1:
        case 3:
            o->w2 = v0;
            {
                unsigned short *p = actor_getCharBattleTableEntry(a, 1, o->w2);
                if (p) {
                    o->w0 = actor_getCharHitValue(a, 1, (((*p >> 8) & 0xff) - 1) & 0xff);
                } else {
                    o->w0 = 0;
                }
            }
            break;
        }
        return n;
    }
    return 0;
}
