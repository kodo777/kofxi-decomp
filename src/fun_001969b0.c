#include "symbols.h"
#include "port.h"
typedef struct { char pad[0x8c]; unsigned char b8c; } P;
typedef struct { unsigned char pad[4]; unsigned char b4; unsigned char b5; unsigned char b6; } A;
typedef struct {
    char pad[0x58];
    unsigned char b58, b59, b5a, b5b;
    int i5c;
    void *p60;
    unsigned char b64, b65;
} R;
typedef struct {
    unsigned char f0, f1, f2, f3;
    int i4;
    void *p8;
    unsigned char fc, fd;
} S;
typedef struct {
    char pad[0x48];
    S s;
    char pad2[0x90 - 0x58];
    unsigned short h90;
} Q;
extern int g_9bd170;
extern int g_9bd0f0;
typedef struct {
    char pad0[7];
    unsigned char b7;
    unsigned char b8;
} Inp;
extern unsigned char g_9bd0e8;
extern unsigned char g_9bd168;
extern float g_9bd0d8;
extern float g_9bd0d0;
extern float g_9bd158;
extern float g_9bd150;
extern float g_9bd088;
extern float g_9bd108;
extern float g_9bd080;
extern float g_9bd100;
extern short g_9bd0a8;
extern short g_9bd0a0;
extern short g_9bd128;
extern short g_9bd120;
extern short g_9bd0b8;
extern short g_9bd0b0;
extern short g_9bd138;
extern short g_9bd130;
extern short g_9bd098;
extern short g_9bd090;
extern short g_9bd118;
extern short g_9bd110;
extern short g_9bd190;
typedef struct { char pad[0x68]; short h68; short h6a; unsigned char b6c, b6d; } R6;
extern unsigned char g_9bd078;
extern unsigned short g_9bd160;
extern unsigned char g_9bd070;
typedef struct {
    char pad0[0x8c];
    unsigned char b8c;
    float f90;
    float f94;
    char pad98[0x52];
    unsigned short h_ea;
    char pad_ec[0x2b2];
    unsigned char b39e;
    unsigned char b39f;
} Obj97;
extern Obj97 *g_9bd178;
extern void *g_9bd140;
extern void *g_9bd148;
extern void *g_9bd188;
typedef struct {
    char pad0[0x8c];
    unsigned char b8c;
    float f90;
    float f94;
    char pad98[0x52];
    unsigned short h_ea;
    char pad_ec[0x2b2];
    unsigned char b39e;
    unsigned char b39f;
} Obj97b;
extern void *g_9bd0c0;
extern unsigned short g_9bd0e0;
extern Obj97b *g_9bd0f8;
extern void *g_9bd180;
#include "scene.h"
typedef struct {
    char pad0[0x8c];
    unsigned char b8c;
    float f90;
    float f94;
    char pad98[0x3a4 - 0x98];
    unsigned short h3a4;
} Obj97m;
typedef struct {
    char pad0[0x10];
    Obj97m *obj;
} Mem97m;
extern int actor_getAttackParam(unsigned short, unsigned char, int);
extern void actor_checkPushPair(void *a, void *b, int c, int d);
void actor_recordBoxContact(A *a, A *b);
int actor_testBoxOverlap(short *a, short *b, short c);
void actor_recordHitPoint(void);
void actor_loadAttackParam(unsigned char *a);
unsigned char actor_getCheckAttackParam0(int a);
int actor_checkDefenderBoxFlag(void);
int actor_setupCheckAttacker(void);
int actor_setupCheckDefender(void);
void actor_clearPushTable(void);
void actor_runPushChecks(void);

/* actor_recordBoxContact 0x1969B0, 304 bytes */
/* desc: Stores both sides' box data and actor pointers into the contact records and marks the current record as hit. */
void actor_recordBoxContact(A *a, A *b) {
    R *r;
    Q *q;
    S *t;
    if (g_9bd178->b8c & 2) a->b5 |= 0x40; else a->b5 &= 0xbf;
    if (g_9bd0f8->b8c & 2) b->b5 |= 0x40; else b->b5 &= 0xbf;
    q = g_9bd148;
    t = &q->s;
    r = (R *)g_9bd0c8;
    r->b58 = 1;
    r->b59 = a->b4;
    r->b5a = a->b5;
    r->b5b = a->b6;
    r->i5c = g_9bd170;
    r->p60 = g_9bd178;
    r->b64 = b->b4;
    r->b65 = b->b5;
    if (!(q->s.f0 & 1)) {
        t->f0 = 1;
        t->f1 = b->b4;
        t->f2 = b->b5;
        t->f3 = b->b6;
        t->i4 = g_9bd0f0;
        t->p8 = g_9bd0f8;
        t->fc = a->b4;
        t->fd = a->b5;
    }
    ((Q *)g_9bd148)->h90 |= 1;
}
/* actor_testBoxOverlap 0x196AE0, 1072 bytes */
/* desc: Tests two scaled and mirrored boxes for overlap on both axes, returning 0 if they overlap and -1 if not. */
int actor_testBoxOverlap(short *a, short *b, short c)
{
    short d, e, s;
    if (c > 0) return -1;

    g_9bd0b8 = ((short *)g_9bd0c0)[0];
    g_9bd0a8 = b[0];
    if (!(g_9bd0e8 & 2)) g_9bd0a8 = -g_9bd0a8;
    g_9bd088 = g_9bd0a8 * g_9bd0d8;
    g_9bd0b8 += (short)g_9bd088;
    g_9bd138 = ((short *)g_9bd140)[0];
    g_9bd128 = a[0];
    if (!(g_9bd168 & 2)) g_9bd128 = -g_9bd128;
    g_9bd108 = g_9bd128 * g_9bd158;
    g_9bd138 += (short)g_9bd108;
    d = math_fabsf(g_9bd0b8 - g_9bd138);
    if (d < 0) d = -d;
    g_9bd088 = (int)((Inp *)b)->b7 *g_9bd0d8;
    g_9bd098 = g_9bd088;
    g_9bd108 = (int)((Inp *)a)->b7 *g_9bd158;
    g_9bd118 = g_9bd108;
    s = g_9bd098 + g_9bd118;
    if (s <= d) return -1;
    {
        g_9bd190 = s - d;
        g_9bd0b0 = ((short *)g_9bd0c0)[1];
        g_9bd0a0 = b[1];
        if (!(g_9bd0e8 & 1)) g_9bd0a0 = -g_9bd0a0;
        g_9bd080 = g_9bd0a0 * g_9bd0d0;
        g_9bd0b0 += (short)g_9bd080;
        g_9bd130 = ((short *)g_9bd140)[1];
        g_9bd120 = a[1];
        if (!(g_9bd168 & 1)) g_9bd120 = -g_9bd120;
        g_9bd100 = g_9bd120 * g_9bd150;
        g_9bd130 += (short)g_9bd100;
        e = g_9bd0b0 - g_9bd130;
        if (e < 0) e = -e;
        g_9bd080 = (int)((Inp *)b)->b8 *g_9bd0d0;
        g_9bd090 = g_9bd080;
        g_9bd100 = (int)((Inp *)a)->b8 *g_9bd150;
        g_9bd110 = g_9bd100;
        s = g_9bd090 + g_9bd110;
        if (s <= e) return -1;
        return 0;
    }
}
/* actor_recordHitPoint 0x196F10, 352 bytes */
/* desc: Computes the midpoint of the overlapping region of the two boxes and stores it in the contact record. */
void actor_recordHitPoint(void)
{
  short t0;
  short a1;
  short t1;
  short a2;
  short x1;
  short y1;
  short x2;
  short y2;
  short x3;
  short y3;
  short x4;
  short y4;
  short m1;
  x1 = g_9bd138 - g_9bd118;
  y1 = g_9bd0b8 - g_9bd098;
  t0 = x1;
  if (x1 < y1)
  {
    t0 = y1;
  }
  x2 = g_9bd138 + g_9bd118;
  y2 = g_9bd0b8 + g_9bd098;
  a1 = x2;
  if (y2 < x2)
  {
    a1 = y2;
  }
  m1 = (t0 + a1) >> 1;
  x3 = g_9bd130 - g_9bd110;
  y3 = g_9bd0b0 - g_9bd090;
  t1 = x3;
  if (x3 < y3)
  {
    t1 = y3;
  }
  x4 = g_9bd130 + g_9bd110;
  y4 = g_9bd0b0 + g_9bd090;
  a2 = x4;
  if (y4 < x4)
  {
    a2 = y4;
  }
  x4 = (t1 + a2) >> 1;
  ((R6 *) g_9bd0c8)->b6c = g_9bd0e8;
  ((R6 *) g_9bd0c8)->h68 = m1;
  ((R6 *) g_9bd0c8)->h6a = x4;
  ((R6 *) g_9bd0c8)->b6d = g_9bd078;
}
/* actor_loadAttackParam 0x197070, 48 bytes */
/* desc: Looks up the attack parameter for the given box and stores it in a global. */
void actor_loadAttackParam(unsigned char *a)
{
    g_9bd070 = actor_getAttackParam(g_9bd160, a[3], 0);
}
/* actor_getCheckAttackParam0 0x1970A0, 48 bytes */
/* desc: returns attack parameter 0 of the given attack for the character currently set up as the checking attacker */
unsigned char actor_getCheckAttackParam0(int a)
{
    return actor_getAttackParam(g_9bd160, a, 0);
}
/* actor_checkDefenderBoxFlag 0x1970D0, 32 bytes */
/* desc: returns -1 when the flag in the current defender's box data is set */
int actor_checkDefenderBoxFlag(void)
{
    /* with the flag clear the original returns the v0 its caller left: actor_checkBoxPairs's b & (1 << j), 1, 2, 4 or 8,
       never -1, so the box pair is checked. The port's compiler folded the uninitialised read to -1 always (no hit ever
       connected). 0 gives the same result in the only caller, which tests != -1 (docs/PORT.md 'Native checks'). */
    int r PORT_UNINIT(0);
    if (g_9bd0c8->flag != 0) {
        r = -1;
    }
    return r;
}
/* actor_setupCheckAttacker 0x1970F0, 160 bytes */
/* desc: loads the queued attacker's box check globals and returns -1 if it should not be checked */
int actor_setupCheckAttacker(void)
{
    if (g_9bd170 & 0x708f00) {
        g_9bd188 = g_9bd178;
        g_9bd140 = g_9bd178;
        g_9bd148 = (char *)g_9bd178 + 0x314;
        g_9bd168 = g_9bd178->b8c;
        g_9bd158 = g_9bd178->f90;
        g_9bd150 = g_9bd178->f94;
        g_9bd160 = g_9bd178->h_ea;
        return -(short)!((unsigned char)(g_9bd178->b39f & g_9bd178->b39e) & 0xf);
    }
    return -1;
}
/* actor_setupCheckDefender 0x197190, 160 bytes */
/* desc: loads the queued defender's box check globals and returns -1 if it should not be checked */
int actor_setupCheckDefender(void)
{
    if (g_9bd0f0 & 0x608f00) {
        g_9bd180 = g_9bd0f8;
        g_9bd0c0 = g_9bd0f8;
        g_9bd0c8 = (void *)((char *)g_9bd0f8 + 0x314);
        g_9bd0e8 = g_9bd0f8->b8c;
        g_9bd0d8 = g_9bd0f8->f90;
        g_9bd0d0 = g_9bd0f8->f94;
        g_9bd0e0 = g_9bd0f8->h_ea;
        return -(short)!((unsigned char)(g_9bd0f8->b39f & g_9bd0f8->b39e) & 0xf);
    }
    return -1;
}
/* actor_clearPushTable 0x197230, 96 bytes */
/* desc: clears the 12 by 12 table of push amounts between side members */
void actor_clearPushTable(void)
{
    int i, j;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            g_9bcf50[i][j] = 0;
        }
    }
}
/* actor_runPushChecks 0x197290, 432 bytes */
/* desc: clears the push table, tests every pair of side members for body overlap and then applies the pushes */
void actor_runPushChecks(void)
{
    int i, j, k, l;
    Mem97m *m;
    Mem97m *n;
    Obj97m *o;
    Obj97m *p;
    Side *s;
    Side *t;

    actor_clearPushTable();
    for (i = 0; i < 4; i++) {
        s = &g_sides[i];
        for (j = 0; j < 3; j++) {
            m = (Mem97m *)s->memberPtr[j];
            if (m != 0) {
                o = m->obj;
                if (!(o->h3a4 & 0x38)) {
                    g_9bd148 = (char *)o + 0x314;
                    g_9bd140 = o;
                    g_9bd168 = o->b8c;
                    g_9bd158 = o->f90;
                    g_9bd150 = o->f94;
                    for (k = 0; k < 4; k++) {
                        t = &g_sides[k];
                        for (l = 0; l < 3; l++) {
                            n = (Mem97m *)t->memberPtr[l];
                            if (n != 0) {
                                p = n->obj;
                                if (m != n && !(p->h3a4 & 0x38)) {
                                    *(void **)&g_9bd0c8 = (char *)p + 0x314;
                                    g_9bd0c0 = p;
                                    g_9bd0e8 = p->b8c;
                                    g_9bd0d8 = p->f90;
                                    g_9bd0d0 = p->f94;
                                    actor_checkPushPair(o, p, i, k);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    actor_applyAllPushes();
}
