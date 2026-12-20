/* NON-MATCHING best attempt: no new gain: declaration permutations of s3/s4/s1 and s1 types (uchar/short/ushort/uint/long/char) do not exceed 96.0%. */
/* NON-MATCHING best attempt: best 96.0%: '#pragma opt_propagation off' (push/pop around the function) fixes the a->f36F lbu order in all 4 calls; only register words left (s1 kind flag vs s3 = side_getMemberActor result swapped, 36 words). colorsolve: n37 (var s1, cost 16, deg 69) must colour before n54 (temp of the 189fe0 call, cost 31, deg 73); needs n54 cost ~8. Tried this round: opt_common_subs off (84%), register int s1 (no change), s1=2/3 after a->f4DC+1 (no change), ternary for s1 in case 0 (93.9%). Next: permuter (register-only diffs) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_calcAttackDamage FUN_0018c2d0_shared_h
#define actor_calcAttackParam9Loss FUN_0018c4d0_shared_h
#define FUN_0018c600 FUN_0018c600_shared_h
#define actor_getDamageLevel FUN_00190d70_shared_h
#define FUN_00190dd0 FUN_00190dd0_shared_h
#define mem_setBytes FUN_0019f590_shared_h
#define maxS16 maxS16_shared_h
#define side_addI44 side_addI44_shared_h
#include "symbols.h"
#undef actor_calcAttackDamage
#undef actor_calcAttackParam9Loss
#undef FUN_0018c600
#undef actor_getDamageLevel
#undef FUN_00190dd0
#undef mem_setBytes
#undef maxS16
#undef side_addI44

typedef struct Ob18c {
    char pad0[0xdc];
    unsigned int fDC;
    char pad1[0xea - 0xe0];
    unsigned short fEA;
    char pad2[0xf8 - 0xec];
    unsigned int fF8;
    char pad3[0x36f - 0xfc];
    unsigned char f36F;
    char pad4[0x494 - 0x370];
    unsigned int f494;
    char pad5[0x4a8 - 0x498];
    short f4A8;
    char pad5a[0x4bc - 0x4aa];
    short f4BC;
    char pad5b[0x4c4 - 0x4be];
    short f4C4;
    char pad5c[0x4dc - 0x4c6];
    short f4DC;
    char pad6[0x4ec - 0x4de];
    short f4EC;
    short f4EE;
    char pad7[0x518 - 0x4f0];
    struct Ob18c *f518;
} Ob18c;

typedef struct Buf18c {
    char pad[8];
    char c8;
    short ca;
    short cc;
} Buf18c;

extern void *mem_setBytes(void *p, int v, int n);
extern Ob18c *side_getMemberActor(unsigned int a);
extern unsigned int actor_getDamageSourceId(Ob18c *o);
extern short actor_getAttackParam(int a, unsigned short b, int c);
extern int actor_calcAttackDamage(unsigned int, int, int, unsigned int, int, int, int, int, void *);
extern int actor_calcAttackParam9Loss(unsigned int, int, int, unsigned int, int, int, int, int, void *);
extern int FUN_0018c600(unsigned int, int, int, unsigned int, int, int, int, int, void *);
extern int actor_getDamageLevel(int a);
extern int FUN_00190dd0(unsigned int a, int b);
extern short maxS16(short a, short b);
extern void side_addI44(int side, int n);
extern void side_pushDamageRecord(int side, void *p);

/* FUN_0018c780 0x18C780, 1184 bytes */
#pragma push
#pragma opt_propagation off
void FUN_0018c780(Ob18c *a, unsigned char kind)
{
    Buf18c buf;
    unsigned int s0;
    Ob18c *s3;
    Ob18c *s4;
    int s1;
    int s2;
    int s6;
    int s7;
    int fp;

    fp = 0;
    s7 = 0;
    s6 = 0;
    s2 = 0;
    mem_setBytes(&buf, 0, 14);
    s4 = a->f518;
    s3 = side_getMemberActor(s4->fDC);
    s0 = a->f36F;
    if (s4 != 0) {
        switch (kind) {
        case 0: {
            int t;
            s3->f4DC += actor_getAttackParam(s4->fEA, s0, 11);
            a->f4DC = a->f4DC + (short) (actor_getAttackParam(s4->fEA, s0, 13) + 1);
            if (s4->f494 & 0x400000) {
                s1 = 1;
            } else {
                s1 = 0;
            }
            s2 = (short) actor_calcAttackDamage(actor_getDamageSourceId(a), a->fEA, a->fF8, actor_getDamageSourceId(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            s6 = (short) FUN_0018c600(actor_getDamageSourceId(a), a->fEA, a->fF8, actor_getDamageSourceId(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            fp = (short) actor_getAttackParam(s4->fEA, s0, 15) * 100;
            t = actor_getDamageLevel((short) s2);
            a->f4EC = a->f4EC - (short) FUN_00190dd0(s4->fDC, t);
            a->f4EE = maxS16(a->f4EE, (short) t);
            break;
        }
        case 1: {
            int x = actor_getAttackParam(s4->fEA, s0, 11);
            if (x != 0) {
                short v = (short)x / 4;
                if (v != 0) {
                    s3->f4DC = s3->f4DC + v;
                } else {
                    s3->f4DC = s3->f4DC + 1;
                }
            }
            a->f4DC = a->f4DC + 1;
            s1 = 2;
            s2 = (short) actor_calcAttackDamage(actor_getDamageSourceId(a), a->fEA, a->fF8, actor_getDamageSourceId(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            s7 = (short) actor_calcAttackParam9Loss(actor_getDamageSourceId(a), a->fEA, a->fF8, actor_getDamageSourceId(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            break;
        }
        case 2: {
            int x = actor_getAttackParam(s4->fEA, s0, 11);
            if (x != 0) {
                short v = (short)x / 4;
                if (v != 0) {
                    s3->f4DC = s3->f4DC + v;
                } else {
                    s3->f4DC = s3->f4DC + 1;
                }
            }
            a->f4DC = a->f4DC + 1;
            s1 = 3;
            s2 = (short) actor_calcAttackDamage(actor_getDamageSourceId(a), a->fEA, a->fF8, actor_getDamageSourceId(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            s7 = 0;
            break;
        }
        }
        if (s4->fDC & 0x100000) {
            s6 = 0;
            s7 = 0;
            fp = 0;
        }
        if (s4->fF8 & 0x800008) {
            s6 = 0;
        }
        a->f4A8 = a->f4A8 + s2;
        a->f4BC = a->f4BC + s6;
        a->f4C4 = a->f4C4 + s7;
        side_addI44((s4->fDC & 0xc) >> 2, fp);
        buf.c8 = s1;
        buf.ca = -(short) s6;
        buf.cc = -(short) s7;
        side_pushDamageRecord((s4->fDC & 0xc) >> 2, &buf);
    }
}
#pragma pop
