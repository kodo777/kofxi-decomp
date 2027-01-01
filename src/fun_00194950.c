#include "symbols.h"
extern int g_9bd170;
extern int g_9bd178;
extern int g_9bd0f0;
extern int g_9bd0f8;
extern char *g_9bd148;
extern unsigned char D_365BC0[];
extern unsigned char g_9bd078;
extern unsigned short g_9bd160;
typedef int (*Fn194)(int, int, int);
extern Fn194 D_365EA0[];
extern unsigned short g_9bd0e0;
extern char *g_9bd188;
extern short actor_setupCheckAttacker(void);
extern short actor_setupCheckDefender(void);
extern short actor_checkDefenderBoxFlag(void);
extern void actor_resolveBoxPair(void *a, void *b);
extern unsigned char *actor_getCharHitTable(unsigned short a, unsigned char b);
extern int (*D_365EA0[])(int, int, int);
void actor_runQueuedHitChecks(void);
int actor_checkBoxPairs(void);
int actor_checkBoxPair(unsigned short a, unsigned short b);
short actor_dispatchAttackCheck(int idx, int b, int c);
int func_00194D30(void);
int actor_attackCheckSetParam(int a, int b, int c);
int actor_attackCheckPass(void);
short actor_attackCheckRemapKind(int a, int b, int c);
short actor_dispatchDefenseCheck(int a, int b, int c);
int actor_boxCheckReject(int a, int b);
int actor_boxCheckFlag10(int a, unsigned char b);
int actor_boxCheckFlag08(int a, unsigned char b);
int actor_boxCheckFlag04(int a, unsigned char b);
int actor_boxCheckFlag02(int a, unsigned char b);
int actor_boxCheckFlag01(int a, unsigned char b);
int actor_boxCheckOnlyKind6F(int a, unsigned char b);
int actor_boxCheckRejectKinds15To27(int a, unsigned char b);
short actor_boxCheckRemapKind(int a, int b, int c);
int func_001950E0(int a, unsigned char b);
int func_00195130(int a, unsigned char b);
int func_00195160(int a, unsigned char b);
int actor_boxCheckAttr20Flag80Off(int a0, unsigned char a1);
int actor_boxCheckAttr20Flag80On(int a0, unsigned char a1);

/* actor_runQueuedHitChecks 0x194950, 400 bytes */
/* desc: Checks every queued actor against every queued actor of another side, then empties the queue. */
void actor_runQueuedHitChecks(void)
{
    unsigned short i = 0;
    unsigned short j = 0;
    short n;
    short m;

    if (*(unsigned short *)&g_9bd198 != 0) {
        for (n = *(unsigned short *)&g_9bd198; n > 0; n--) {
            g_9bd178 = g_9bd1a0[i * 2];
            g_9bd170 = g_9bd1a0[i * 2 + 1];
            i++;
            if (actor_setupCheckAttacker() != -1) {
                for (m = g_9bd198; m > 0; m--) {
                    g_9bd0f8 = g_9bd1a0[j * 2];
                    g_9bd0f0 = g_9bd1a0[j * 2 + 1];
                    j++;
                    if (actor_setupCheckDefender() != -1 && (g_9bd170 & 0xC) != (g_9bd0f0 & 0xC)) {
                        if ((short)actor_checkBoxPairs() == -1) break;
                    }
                }
                j = 0;
            }
        }
        g_9bd198 = 0;
    }
    actor_runLinkSwaps();
}
/* actor_checkBoxPairs 0x194AE0, 288 bytes */
/* desc: Loops over the enabled attack boxes of one actor against the enabled boxes of the other. */
int actor_checkBoxPairs(void)
{
    unsigned short i;
    unsigned short j;
    unsigned char a;
    unsigned char b;

    a = ((unsigned char *) g_9bd148)[0x8B] & ((unsigned char *) g_9bd148)[0x8A];
    b = ((unsigned char *) g_9bd0c8)[0x8B] & ((unsigned char *) g_9bd0c8)[0x8A];
    for (i = 0; i < 4; i++) {
        if (a & (1 << i)) {
            if (*(unsigned short *) (g_9bd148 + 0x90) & 3)
                return -1;
            for (j = 0; j < 4; j++) {
                if ((b & (1 << j)) && actor_checkDefenderBoxFlag() != -1)
                    actor_checkBoxPair(i, j);
            }
        }
    }
    return 0;
}
/* actor_checkBoxPair 0x194C00, 240 bytes */
/* desc: Checks one box against one box through the two handler tables and then the overlap routine. */
int actor_checkBoxPair(unsigned short a, unsigned short b)
{
    int t1;
    unsigned char *p;
    unsigned char *q;
    int t0;
    unsigned char t2;

    p = (unsigned char *) g_9bd148 + a * 10;
    t0 = p[4];
    q = (unsigned char *) g_9bd0c8 + b * 10;
    t1 = q[4];
    t2 = D_365BC0[t0];

    if (actor_dispatchAttackCheck(t2, t0, p[6]) == -1) {
        return -1;
    }
    if (actor_dispatchDefenseCheck(t2, t0, t1) == -1) {
        return -1;
    }
    actor_resolveBoxPair(p, q);
    return -1;
}
/* actor_dispatchAttackCheck 0x194CF0, 80 bytes */
/* desc: Calls the box check handler selected by the attack class index. */
short actor_dispatchAttackCheck(int idx, int b, int c)
{
    return g_365d00[(unsigned char)idx]();
}

int func_00194D30(void)
{
    return -1;
}
/* actor_attackCheckSetParam 0x194D40, 64 bytes */
/* desc: Box check handler that stores an attack parameter of the current character and returns 0. */
int actor_attackCheckSetParam(int a, int b, int c)
{
    g_9bd078 = actor_getCheckAttackParam0(c);
    return 0;
}

/* 0x194D70 */
/* desc: Box check handler that always returns 0 so checking continues. */
int actor_attackCheckPass(void)
{
    return 0;
}
/* actor_attackCheckRemapKind 0x194D80, 144 bytes */
/* desc: Box check handler that remaps a character-specific kind through the character table and dispatches to that handler. */
short actor_attackCheckRemapKind(int a, int b, int c)
{
    unsigned char *p = (unsigned char *)actor_getCharHitTable(g_9bd160, 2);
    unsigned char t = D_365BC0[(unsigned char)(p[(unsigned char)((unsigned char)b - 0x70)] + 0x80)];
    return ((int (*)(unsigned char, int, int))g_365d00[t])(t, b, c);
}
/* desc: Calls the second box check handler selected by the class of the other box's kind. */
short actor_dispatchDefenseCheck(int a, int b, int c)
{
    return D_365EA0[D_365BC0[(unsigned char)c]](a, b, c);
}
/* desc: Box check handler that always returns -1. */
int actor_boxCheckReject(int a, int b)
{
    return -1;
}
/* desc: Box check handler that rejects kinds 15-27 or when bit 0x10 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag10(int a, unsigned char b)
{
  if ((((unsigned char) (b - 15)) > (13 - 1)) && (!(((unsigned char *) g_9bd148)[0x8c] & 0x10)))
  {
    return 0;
  }
  return -1;
}
/* desc: Box check handler that rejects kinds 15-27 or when bit 0x08 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag08(int a, unsigned char b)
{
  if (((unsigned char) (b - 15)) > (13 - 1))
  {
    if (!(((unsigned char *) g_9bd148)[0x8c] & 0x8))
    {
      return b * 0;
    }
    b++;
 goto dummy_label_769977; dummy_label_769977: ;
    b--;
  }
  return -1;
}
/* desc: Box check handler that rejects kinds 15-27 or when bit 0x04 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag04(int a, unsigned char b)
{
  if (((unsigned char) (b - 15)) > (13 - 1))
  {
    if (!(((unsigned char *) g_9bd148)[0x8c] & 0x4))
    {
      return 0;
    }
  }
  return -1;
}
/* desc: Box check handler that rejects kinds 15-27 or when bit 0x02 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag02(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) > 12) {
        if (!(((unsigned char *)g_9bd148)[0x8c] & 0x2))
            return 0;
    }
    return -1;
}
/* desc: Box check handler that rejects kinds 15-27 or when bit 0x01 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag01(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) > 12) {
        if (!(((unsigned char *)g_9bd148)[0x8c] & 0x1))
            return 0;
    }
    return -1;
}
/* desc: Box check handler that returns 0 only for kind 0x6F and -1 otherwise. */
int actor_boxCheckOnlyKind6F(int a, unsigned char b)
{
    return b != 0x6f ? -1 : 0;
}
/* desc: Box check handler that returns -1 for kinds 15-27 and 0 otherwise. */
int actor_boxCheckRejectKinds15To27(int a, unsigned char b)
{
    return -((unsigned char)(b - 15) < 13);
}
/* desc: Box check handler that remaps a character-specific kind through the character table and dispatches to that defense
 * handler. */
short actor_boxCheckRemapKind(int a, int b, int c)
{
    return D_365EA0[D_365BC0[(unsigned char)(actor_getCharHitTable(g_9bd0e0, 2)[(unsigned char)((c & 0xff) - 0x70)] + 0x80)]](a, b, c);
}

int func_001950E0(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) < 13) {
        if (g_9bd0f0 & 0x600c00) return 0;
    }
    return -1;
}

int func_00195130(int a, unsigned char b)
{
    return -(short)((unsigned char)(b - 15) >= 13);
}

int func_00195160(int a, unsigned char b)
{
    return -(short)((unsigned char)(b - 15) >= 13);
}

#define FSTUB(n) int func_##n(void) { return -1; }
FSTUB(00195190) FSTUB(001951A0) FSTUB(001951B0) FSTUB(001951C0)
FSTUB(001951D0) FSTUB(001951E0) FSTUB(001951F0) FSTUB(00195200)
FSTUB(00195210) FSTUB(00195220) FSTUB(00195230) FSTUB(00195240)
FSTUB(00195250) FSTUB(00195260) FSTUB(00195270) FSTUB(00195280)
FSTUB(00195290) FSTUB(001952A0) FSTUB(001952B0) FSTUB(001952C0)
FSTUB(001952D0) FSTUB(001952E0) FSTUB(001952F0) FSTUB(00195300)
FSTUB(00195310) FSTUB(00195320) FSTUB(00195330) FSTUB(00195340)
FSTUB(00195350) FSTUB(00195360) FSTUB(00195370) FSTUB(00195380)
FSTUB(00195390) FSTUB(001953A0) FSTUB(001953B0) FSTUB(001953C0)
FSTUB(001953D0) FSTUB(001953E0) FSTUB(001953F0) FSTUB(00195400)
FSTUB(00195410) FSTUB(00195420) FSTUB(00195430) FSTUB(00195440)
FSTUB(00195450) FSTUB(00195460) FSTUB(00195470) FSTUB(00195480)
FSTUB(00195490) FSTUB(001954A0) FSTUB(001954B0) FSTUB(001954C0)
FSTUB(001954D0) FSTUB(001954E0) FSTUB(001954F0) FSTUB(00195500)
FSTUB(00195510) FSTUB(00195520) FSTUB(00195530) FSTUB(00195540)
/* actor_boxCheckAttr20Flag80Off 0x195550, 192 bytes */
/* desc: Box check handler passing kinds outside 15-28 when state bits 0xC00, actor bit 0x2000 and box bit 0x80 are clear and the
 * anim attribute class is 0x20. */
int actor_boxCheckAttr20Flag80Off(int a0, unsigned char a1)
{
  unsigned char r = 0;
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    char *p = g_9bd188;
    if (!(*(int *) (p + 0x490) & 0x2000))
    {
      if (!(*(unsigned char *) (g_9bd148 + 0x8C) & 0x80))
      {
        unsigned char t = actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC));
        switch (t & 0xF0)
        {
        case 0x20:
          r = 1;
          break;
        }
        if (r)
        {
          return 0;
        }
      }
    }
  }
  return -1;
}
/* actor_boxCheckAttr20Flag80On 0x195610, 192 bytes */
/* desc: Box check handler passing kinds outside 15-28 when state bits 0xC00 and actor bit 0x2000 are clear, box bit 0x80 is set
 * and the anim attribute class is 0x20. */
int actor_boxCheckAttr20Flag80On(int a0, unsigned char a1)
{
  unsigned char r = 0;
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > 13)
  {
    char *p = g_9bd188;
    if (!(*(int *) (p + 0x490) & 0x2000))
    {
      if (*(unsigned char *) (g_9bd148 + 0x8C) & 0x80)
      {
        unsigned char t = actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC));
        switch (t & 0xF0)
        {
        case 0x20:
          r = 1;
          break;
        }
        if (r)
        {
          return 0;
        }
      }
    }
  }
  return -1;
}
