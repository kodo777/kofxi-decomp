#include "symbols.h"
#include "port.h"
typedef struct Mem18de { char pad[0x10]; struct Mem18de2 *p10; } Mem18de;
struct Mem18de2 { char pad[0xdc]; int flags; };
#include "practice.h"
extern char *actor_getCharFrameAttrTable(unsigned short a);
unsigned short *actor_getCharSubScriptTable(unsigned int flags, unsigned short idx, unsigned char sub);
int com_getCharDecisionData(unsigned short a);
int com_getCommonParamData(void);
int com_getCommonDecisionData(void);
char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3);
int com_getDecisionTable(unsigned char a, unsigned char b);
int com_getCommonParamTable(int idx);
int actor_getCharParamTableBase(unsigned short a);
int actor_getCharParamTable(unsigned char a, unsigned char b);
int actor_getCharBattleTableBase(unsigned short a);
int actor_getCharBattleTable(int a, int b);
int actor_getDamageSourceId(struct Mem18de2 *a);
short actor_getDamageTableValue(int a, int b, int c);
short actor_getAttackParam(unsigned char a, unsigned short b, unsigned char c);
unsigned char actor_getAnimFrameAttr(int f, int id, int idx, int off, int t);
short actor_getCharBattleTable11Value(unsigned char a);
int actor_getCharFrameAttrEntry(unsigned char a, unsigned char b);
unsigned char *actor_getCharBattleTableEntry(unsigned char a, unsigned char b, unsigned char c);

/* desc: Returns the indexed sub-script table from the character resource, chosen by the class flags. */
/* p is read uninitialized (t0) when flags has none of 0x8300, 0x600C00, 0x1803000: a bug in the original. What the PS2
   has there, traced through every path of the three callers of actor_setAnimSubScript (2026-12-13, docs/PORT-STATCHECK.md
   'Uninitialized locals'): 0 from bullet_startPendingAttackAnim (the t argument of actor_getAnimFrameAttr), s_361f50 from
   actor_startPartnerAnim and actor_startExtraAnim (actor_getAnimAttrType leaves t0 just past its table's initializer). */
unsigned short *actor_getCharSubScriptTable(unsigned int flags, unsigned short idx, unsigned char sub) {
    unsigned char k = g_charSlot[idx];
    unsigned short *p PORT_UNINIT(port_regT0);
    unsigned int v;
    if (flags & 0x8300) {
        p = (unsigned short *)g_charRes[k].f60;
    }
    if (flags & 0x600C00) {
        p = (unsigned short *)g_charRes[k].f64;
    }
    if (flags & 0x1803000) {
        return 0;
    } else if (p) {
        v = p[sub];
        if (v == 0xffff) {
            v = p[0];
        }
        return (unsigned short *)((char *)p + (v & 0xffff));
    } else {
        return 0;
    }
}
/* com_getCharDecisionData 0x18DC20, 64 bytes */
/* desc: Returns the character resource's CPU decision data at +0x68. */
int com_getCharDecisionData(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f68;
}
/* com_getCommonParamData 0x18DC60, 16 bytes */
/* desc: Returns the shared CPU parameter data bound from pack 5 entry 9. */
int com_getCommonParamData(void)
{
    return g_9bbbf8;
}
/* com_getCommonDecisionData 0x18DC70, 16 bytes */
/* desc: Returns the shared CPU decision data bound from pack 5 entry 10. */
int com_getCommonDecisionData(void)
{
    return g_9bbbf0;
}
/* com_getCharRangeList 0x18DC80, 64 bytes */
/* desc: Returns one of the sub-lists inside the character's CPU range entry. */
char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3)
{
    char *p = com_getCharRangeData(a0, a1, a2);
    char *r;
    if (p != 0) {
        r = p + ((unsigned short *)p)[a3];
    } else {
        r = 0;
    }
    return r;
}
/* fun_0018dcc0 0x18DCC0, 96 bytes */
/* desc: Returns the indexed table from the shared (id 0xFF) or per-character CPU decision data. */
int com_getDecisionTable(unsigned char a, unsigned char b)
{
    int base;
    if (a == 0xFF) {
        base = com_getCommonDecisionData();
    } else {
        base = com_getCharDecisionData(a);
    }
    if (base != 0) {
        return base + *(unsigned short *)(base + b * 2);
    }
    return 0;
}
/* com_getCommonParamTable 0x18DD20, 64 bytes */
/* desc: Returns the indexed table inside the shared CPU parameter data. */
int com_getCommonParamTable(int idx)
{
    char *base = (void *)com_getCommonParamData();
    return base ? (int)base + *(unsigned short *)(base + (idx & 0xFF) * 2) : 0;
}
/* actor_getCharParamTableBase 0x18DD60, 64 bytes */
/* desc: Returns the f20 offset-table pointer of the character resource loaded for the given id. */
int actor_getCharParamTableBase(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f20;
}
/* actor_getCharParamTable 0x18DDA0, 80 bytes */
/* desc: Returns sub-table b of the character's f20 offset table, or 0 if there is no table. */
int actor_getCharParamTable(unsigned char a, unsigned char b)
{
    int p = actor_getCharParamTableBase(a);
    return p ? p + *(unsigned short *)(p + b * 2) : 0;
}
/* actor_getCharBattleTableBase 0x18DDF0, 64 bytes */
/* desc: Returns the f44 offset-table pointer of the character resource, which holds damage, hit and threshold tables. */
int actor_getCharBattleTableBase(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f44;
}
/* actor_getCharBattleTable 0x18DE30, 80 bytes */
/* desc: Returns sub-table b of the character's f44 offset table, or 0 if absent or the offset is 0xFFFF. */
int actor_getCharBattleTable(int a, int b)
{
    int base = actor_getCharBattleTableBase((unsigned char)a);
    unsigned short off;
    if (base != 0) {
        off = *(unsigned short *)(base + (unsigned char)b * 2);
        if (off != 0xffff) base += off;
        else base = 0;
    } else base = 0;
    return base;
}
/* actor_getDamageSourceId 0x18DE80, 80 bytes */
/* desc: Returns the actor's id word, or the id of the side's referenced actor when the id has bits 0xc00 set. */
int actor_getDamageSourceId(struct Mem18de2 *a)
{
    int f = a->flags;
    if (f & 0xc00) {
        f = ((Mem18de *)g_sides[(unsigned)(f & 0xc) >> 2].w64[2])->p10->flags;
    }
    return f;
}
/* desc: Reads an entry of battle sub-table 1 and returns its low or high byte according to game mode, practice settings and play
 * style. */
short actor_getDamageTableValue(int a, int b, int c)
{
    unsigned short *t;
    unsigned short v;

    t = (void *)actor_getCharBattleTable(b & 0xff, 1);
    if (t != 0) {
        v = t[c & 0xff];
        if (g_gameMode == 8) {
            if (g_practice.o0 == 0 && g_practice.o1 == 11 || g_practice.o0 == 2) {
                return v & 0xff;
            }
            return (v >> 8) & 0xff;
        } else if (a & 0x100) {
            return (v >> 8) & 0xff;
        } else if (g_gameMode == 7) {
            return v & 0xff;
        } else if (g_settings.playStyle == 1) {
            return (v >> 8) & 0xff;
        } else if (g_settings.playStyle == 3) {
            return (v >> 8) & 0xff;
        }
        return v & 0xff;
    }
    return 0;
}
/* actor_getAttackParam 0x18E020, 352 bytes */
/* desc: Reads one field of an 18-byte per-character attack record, such as the gauge or score amounts. */
short actor_getAttackParam(unsigned char a, unsigned short b, unsigned char c)
{
    short r = 0;
    unsigned char *p = (void *)actor_getCharBattleTable(a, 0);
    if (p != 0) {
        p = p + b * 18;
        switch (c) {
        case 0: r = p[1]; break;
        case 1: r = p[0]; break;
        case 2: r = p[3]; break;
        case 3: r = p[2]; break;
        case 4: r = p[5]; break;
        case 5: r = p[4]; break;
        case 6: r = p[7]; break;
        case 7: r = p[6]; break;
        case 8: r = p[9]; break;
        case 9: r = p[8]; break;
        case 10: r = ((signed char *)p)[11]; break;
        case 11: r = ((signed char *)p)[10]; break;
        case 12: r = ((signed char *)p)[13]; break;
        case 13: r = ((signed char *)p)[12]; break;
        case 14: r = *(short *)(p + 14); break;
        case 15: r = *(short *)(p + 16); break;
        }
    }
    return r;
}
/* actor_getAnimFrameAttr 0x18E180, 352 bytes */
/* desc: Reads the per-frame byte of the character's animation attribute table selected by the id flags, animation index and frame. */
unsigned char actor_getAnimFrameAttr(int f, int id, int idx, int off, int t)
{
    unsigned short *p;
    int o;
    PORT_FIX(port_regT0 = (void *)t;)   /* t arrives in t0 and nothing here writes t0: the caller sees it after the call */
    switch (t & 0xff) {
    case 0:
        if (f & 0x8300) {
            p = (void *)actor_getCharFrameAttrEntry(id & 0xff, 0);
            if (p) {
                o = p[idx & 0xff];
                if (o == 0xffff) o = p[0];
                return *((unsigned char *)(o + (char *)p) + (off & 0xffff));
            }
        } else if (f & 0x600c00) {
            p = (void *)actor_getCharFrameAttrEntry(id & 0xff, 1);
            if (p) return *((unsigned char *)p + (off & 0xffff));
        } else return 0;
        break;
    case 1:
        if (f & 0x8300) {
            p = (void *)actor_getCharFrameAttrEntry(id & 0xff, 2);
            if (p) {
                o = p[idx & 0xff];
                if (o == 0xffff) o = p[0];
                return *((unsigned char *)(o + (char *)p) + (off & 0xffff));
            }
        } else if (f & 0x600c00) {
            p = (void *)actor_getCharFrameAttrEntry(id & 0xff, 3);
            if (p) return *((unsigned char *)p + (off & 0xffff));
        } else return 0;
        break;
    }
    return 0;
}
/* actor_getCharBattleTable11Value 0x18E2E0, 48 bytes */
/* desc: Returns the first halfword of the character's battle sub-table 11, or 0 if the table is absent. */
short actor_getCharBattleTable11Value(unsigned char a)
{
    short *p = (void *)actor_getCharBattleTable(a, 11);
    if (p != 0) {
        return *p;
    }
    return 0;
}
/* actor_getCharFrameAttrEntry 0x18E310, 80 bytes */
/* desc: Returns entry b of the character's frame attribute offset table, or 0 if there is no table. */
int actor_getCharFrameAttrEntry(unsigned char a, unsigned char b)
{
    char *p = actor_getCharFrameAttrTable(a);
    return p ? (int)p + *(unsigned short *)(p + b * 2) : 0;
}
/* actor_getCharBattleTableEntry 0x18E360, 160 bytes */
/* desc: Returns the 6-byte entry of character battle table 3 or 4, or null. */
unsigned char *actor_getCharBattleTableEntry(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char *p;
    switch (b) {
    case 0:
        p = (void *)actor_getCharBattleTable(a, 3);
        if (p != 0) {
            return p + c * 6;
        }
        break;
    case 1:
        p = (void *)actor_getCharBattleTable(a, 4);
        if (p != 0) {
            return p + c * 6;
        }
        break;
    }
    return 0;
}
