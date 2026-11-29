#include "symbols.h"

typedef struct {
    short m_00, m_02, m_04;
    float m_08;
    short m_0c, m_0e, m_10, m_12;
    char m_14, m_15;
    float m_18, m_1c;
    short m_20, m_22;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    float m_44;
    float m_48;
    float m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
} SprEnt;

typedef struct {
    int count;
    SprEnt *ents;
} EntList;

/* gfx_addSpriteEntryEx 0x13AEC0, 256 bytes */
/* desc: Appends a sprite list entry like gfx_addSpriteEntry but with additional caller-supplied trailing fields. */
void gfx_addSpriteEntryEx(EntList *l, short a1, unsigned short a2, short a3, float f0,
                  short t0, short t1, short t2, short t3,
                  unsigned short p0, unsigned short p1, unsigned char p2,
                  float f1, float f2,
                  unsigned short p3, unsigned short p4,
                  int p5, int p6, int p7, int p8,
                  short p9, short p10, short p11,
                  short p12, short p13, short p14, int p15)
{
    SprEnt *e = &l->ents[l->count];
    e->m_00 = a1;
    e->m_02 = a2;
    e->m_04 = a3;
    e->m_08 = f0;
    e->m_0c = t0;
    e->m_0e = t1;
    e->m_10 = t2;
    e->m_12 = t3;
    e->m_14 = p0 | (p1 << 1);
    e->m_15 = p2;
    e->m_18 = f1;
    e->m_1c = f2;
    e->m_20 = p3;
    e->m_22 = p4;
    e->m_24 = p5;
    e->m_28 = p6;
    e->m_2c = p7;
    e->m_30 = p8;
    e->m_34 = 0;
    e->m_38 = 0;
    e->m_3c = 0;
    e->m_40 = 0;
    e->m_44 = p9;
    e->m_48 = p10;
    e->m_4c = p11;
    e->m_50 = p12;
    e->m_54 = p13;
    e->m_58 = p14;
    e->m_5c = p15;
    l->count++;
}
