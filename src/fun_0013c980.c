#define g_3dc750 g_3dc750_shared_h
#define g_3dc758 g_3dc758_shared_h
#define g_3dc760 g_3dc760_shared_h
#include "symbols.h"
extern unsigned char g_3dc970[];
extern unsigned char s_3dc770[];
extern unsigned char g_3dca70[];
#define CLR do { *(int *)(a + 0x23c) &= ~0x10; *(int *)(a + 0x23c) &= ~0x20; *(int *)(a + 0x23c) |= 0x2000; return 0; } while (0)
#define G(n) (a1 = *(unsigned short *)(o + 0xea), a2 = *(unsigned char *)(o + 0xf7), com_getCharRangeList(*(int *)(o + 0xdc), a1, a2, n))
/* K&R-style, as its definition (0x13D510) */
extern void (*g_comOpStart[])(int, void *);
extern int (*g_comOpDone[])(int, int, int);
#include "actor.h"
#undef g_3dc750
#undef g_3dc758
#undef g_3dc760
extern int g_3dcb6c[];
extern unsigned char g_415c78;
extern unsigned char g_415c80;
extern unsigned char g_415c88;
extern unsigned char g_415c90;
extern unsigned char g_415c98;
extern unsigned char g_415ca0;
/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
/* the script offsets per class: const, so the loads may move past the stores to the actor as in the original */
extern const unsigned char g_3dc750[8];
extern const unsigned char g_3dc758[3];
extern const unsigned char g_3dc760[3];
extern int com_rollDecision(int p);
extern int com_pickJumpResponseType(void *a, int b, int c, int d);
extern int side_getPointActor(int p);
extern int com_updateRangeZone(char *o);
extern char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3);
extern int com_getScriptOpIndex();
extern void pad_feedSlotCommand(int a, int b, int c, int d);
extern void com_startComboOp(int a, void *o);
extern int com_canShiftToPartner(void *o, int a);
extern void com_applyGuardInput(int a, char *o);
extern int com_getThreatRangeLimit();
extern int com_getThreatRangeBand(char *o, short *p);
extern void com_startJumpOp(int op, void *o);
short actor_getHealth(unsigned int a);
int com_chooseGuardResponse(char *a, char *b);
void com_selectScript(char *o);
void com_startScriptOp(int a, char *b);
int com_checkScriptOpDone(int a, int b);
void com_setGuardTarget(char *a0, char *a1);
void com_inputGuardByHeight(int *a, unsigned char *b);
void com_applyInput(unsigned char *a);
void com_doGuardCancel(char *o);
void com_doShiftChange(Actor *o);
void com_holdGuard(char *o);
int com_executeGuardResponse(char *o, void *p);
int com_stepCounterRoll(char *o, short *p);
int com_stepJumpResponse(char *self, short *range, int op);
void com_startProjectileResponse(char *o);
int com_getScriptOpGroup(int a);
int com_calcAiLevel(char *obj);
int com_getHealthRank(char *p);
int com_getHealthCompareRank(char *a);
int com_getTimeRank(void);
unsigned char com_pickClassScript(Actor *a, unsigned char *p);

/* com_chooseGuardResponse 0x13C980, 480 bytes */
/* desc: Rolls and picks a weighted response type to an incoming attack, rejecting choices unsuited to that attack's class. */
int com_chooseGuardResponse(char *a, char *b)
{
    int r;
    int c, d, e;
    if (com_rollDecision(7) == 0) {
        if (!(*(int *)(a + 0x23c) & 0x2000)) {
            return 0;
        }
    }
    r = com_pickWeightedChoice(4, 3);
    *(int *)(a + 0x23c) |= 0x20;
    *(short *)(a + 0x246) = 500;
    c = g_3dc970[(unsigned char)b[0x204]];
    d = s_3dc770[(unsigned char)b[0x204]];
    e = g_3dca70[(unsigned char)b[0x204]];
    switch (r) {
    case 0:
        if (e == 5) CLR;
        *(short *)(a + 0x240) = 0;
        break;
    case 1:
        if (c == 4 || e == 2 || e == 9) CLR;
        *(short *)(a + 0x240) = 1;
        break;
    case 2:
        if (c == 4 || c == 3 || e == 4 || d == 1 || (e - 8) < 2u) CLR;
        *(int *)(a + 0x23c) &= ~0x40;
        *(short *)(a + 0x240) = com_pickJumpResponseType(b, e, d, c) + 2;
        break;
    }
    *(int *)(a + 0x23c) &= ~0x2000;
    return 1;
}
/* com_selectScript 0x13CB60, 304 bytes */
/* desc: Chooses a new behaviour script through the data tables and stores its pointer, or null if none applies. */
void com_selectScript(char *o)
{
    unsigned short a1;
    unsigned char a2;
    int i;
    int j;
    char *p;
    char *q;
    char *r;

    if (side_getPointActor(*(int *)(o + 0xdc)) != 0) {
        i = com_getReactionScriptId(o);
        *(char *)(o + 0x25a) = i;
        if (i == 0xff) {
            *(int *)(o + 0x208) = 0;
            return;
        }
        j = com_updateRangeZone(o);
        p = G(4);
        if (p != 0) {
            i = *(unsigned char *)(p + (j + (i * 8 + 2)));
            *(short *)(o + 0x256) = i;
            p = G(3);
            if (p != 0) {
                i = com_pickClassScript((Actor *)o, (unsigned char *)p + (i * 24 + 2));
                *(short *)(o + 0x258) = i;
                p = G(5);
                if (p != 0) {
                    q = p + (i + 1) * 2;
                    r = G(5);
                    if (r != 0) {
                        *(int *)(o + 0x208) = (int)r + *(unsigned short *)q;
                    }
                }
            }
        }
    }
}
/* com_startScriptOp 0x13CC90, 128 bytes */
/* desc: Counts down the op timer and calls the setup handler for the class of the current script opcode. */
void com_startScriptOp(int a, char *b)
{
    int i = com_getScriptOpGroup(a);
    int r = com_getScriptOpIndex(a, i);
    if (*(short *)(b + 0x20c) > 0) {
        *(short *)(b + 0x20c) = *(short *)(b + 0x20c) - 1;
    } else {
        *(short *)(b + 0x20c) = 0;
    }
    g_comOpStart[i](r, b);
}
/* com_checkScriptOpDone 0x13CD10, 112 bytes */
/* desc: Calls the completion handler for the class of the current script opcode, whose result decides whether the script advances. */
int com_checkScriptOpDone(int a, int b)
{
    int i = com_getScriptOpGroup(a);
    return g_comOpDone[i](i, com_getScriptOpIndex(a, i), b);
}
/* com_setGuardTarget 0x13CD80, 160 bytes */
/* desc: Records the attacker being guarded and a guard height class derived from its attack. */
void com_setGuardTarget(char *a0, char *a1)
{
    if (a1 == 0) {
        a1 = (char *)side_getPointActor(*(int *)(a0 + 220));
        if (a1 == 0) return;
    }
    g_415cb0 = (int)a1;
    {
        int t = s_3dc770[(unsigned char)a1[516]];
        switch (t) {
        case 1:
        case 2:
        case 3:
            g_415cb8 = 1;
            break;
        case 4:
            g_415cb8 = 2;
            break;
        default:
            g_415cb8 = 1;
            break;
        }
    }
}
/* com_inputGuardByHeight 0x13CE20, 192 bytes */
/* desc: Issues the guard direction input matching the attacker's attack height class. */
void com_inputGuardByHeight(int *a, unsigned char *b)
{
    int r;
    a[143] |= 0x80;
    r = actor_getPadSlot(a[55]);
    switch (s_3dc770[b[516]]) {
    case 1:
    case 2:
    case 3:
        pad_feedSlotCommand(r, 8, 0, 1);
        break;
    case 4:
        pad_feedSlotCommand(r, 7, 0, 1);
        break;
    default:
        pad_feedSlotCommand(r, 8, 0, 1);
        break;
    }
}
/* com_applyInput 0x13CEE0, 80 bytes */
/* desc: Sends the pending virtual input words to the player's input slot if either is non-zero. */
void com_applyInput(unsigned char *a)
{
    if (*(volatile unsigned short *)(a + 0x248) != 0 || *(volatile unsigned short *)(a + 0x24a) != 0) {
        pad_feedSlotCommand(actor_getPadSlot(*(int *)(a + 0xdc)), *(unsigned short *)(a + 0x24a), *(unsigned short *)(a + 0x248), 1);
    }
}
/* com_doGuardCancel 0x13CF30, 112 bytes */
/* desc: Performs the cancel action previously chosen and stored at offset 0x240. */
void com_doGuardCancel(char *o)
{
    switch (*(short *)(o + 0x240)) {
    case 0:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(8, o);
        break;
    case 1:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(6, o);
        break;
    case 2:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(7, o);
        break;
    }
}
/* com_doShiftChange 0x13CFA0, 288 bytes */
/* desc: Issues the switch-member input for the chosen partner when that slot is available. */
void com_doShiftChange(Actor *o)
{
    int r;
    int i;
    int n;

    r = 0;
    i = (o->id & 0xc) >> 2;
    for (n = 0; n < g_sides[i].b05; n++) {
        if (*((unsigned char *)o + 0x25d) == (&g_sides[i].b28)[n]) {
            r = n;
            break;
        }
    }
    switch (r) {
    case 0:
        return;
    case 1:
        if (com_canShiftToPartner(o, 0)) {
            o->comOpFirstStep = 1;
            com_startComboOp(9, o);
        }
        return;
    case 2:
        if (com_canShiftToPartner(o, 1)) {
            o->comOpFirstStep = 1;
            com_startComboOp(10, o);
        }
        return;
    }
}
/* com_holdGuard 0x13D0C0, 144 bytes */
/* desc: Keeps applying the guard input in the mode matching the current guard state while an opponent exists. */
void com_holdGuard(char *o)
{
    if (side_getPointActor(*(int *)(o + 0xdc)) != 0) {
        if (*(int *)(o + 0x23c) & 0x80) {
            com_applyGuardInput(2, o);
        } else if (*(unsigned char *)(o + 0x21c) == 0xb) {
            com_applyGuardInput(1, o);
        } else {
            com_applyGuardInput(0, o);
        }
        *(int *)(o + 0x238) &= ~0x40;
    }
}
/* com_executeGuardResponse 0x13D150, 384 bytes */
/* desc: Once the attack is within range and height, carries out the chosen guard, roll or counter response. */
int com_executeGuardResponse(char *o, void *p)
{
    int a = com_getThreatRangeBand(o, p);
    int b = com_getThreatRangeLimit(o, p);
    if (*(int *)(o + 0x23c) & 0x800) {
        return 0;
    }
    if (!com_isThreatInHeightRange(o, p)) {
        return 0;
    }
    if (b < a) {
        return 0;
    }
    if (*(int *)(o + 0x490) & 0x2000) {
        if (*(short *)(o + 0x20c) == 0) {
            *(int *)(o + 0x23c) &= ~0x20;
            return 0;
        }
    }
    switch (*(short *)(o + 0x240)) {
    case 0:
        *(int *)(o + 0x23c) |= 0x200;
        com_applyGuardInput(2, o);
        *(int *)(o + 0x238) &= ~0x40;
        break;
    case 1:
        if (!com_stepCounterRoll(o, p)) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (!com_stepJumpResponse(o, p, *(short *)(o + 0x240) - 2)) {
            return 0;
        }
        break;
    case 4:
    case 5:
        if (!com_stepJumpResponse(o, p, *(short *)(o + 0x240) + 5)) {
            return 0;
        }
        break;
    }
    return 1;
}
/* com_stepCounterRoll 0x13D2D0, 144 bytes */
/* desc: Starts the roll response once while the attacker is outside the closest range band, otherwise abandons the decision. */
int com_stepCounterRoll(char *o, short *p)
{
    int a;
    int b;
    if (com_getThreatRangeBand(o, p) <= 0) {
        a = *(int *)(o + 0x23c) & ~0x10;
        b = a & ~0x20;
        *(int *)(o + 0x23c) = a;
        *(int *)(o + 0x23c) = b;
        *(int *)(o + 0x23c) = b | 0x2000;
        return 0;
    } else {
        int f = *(int *)(o + 0x23c);
        if (!(f & 0x40)) {
            *(int *)(o + 0x23c) = f | 0x40;
            *(int *)(o + 0x214) = 1;
            com_startComboOp(3, o);
        }
        return 1;
    }
}
/* desc: Counts down and feeds the chosen jump response (com_startJumpOp operand 0, 1, 9 or 10: jump up / forward, super jump up /
 * forward) to get over an incoming attack, abandoning it if the threat is in the closest range band. */
int com_stepJumpResponse(char *self, short *range, int op) {
    int a;
    int b;
    if (com_getThreatRangeBand(self, range) <= 0) {
        a = *(int *)(self + 0x23c) & ~0x10;
        b = a & ~0x20;
        *(int *)(self + 0x23c) = a;
        *(int *)(self + 0x23c) = b;
        *(int *)(self + 0x23c) = b | 0x2000;
        return 0;
    }
    if (!(*(int *)(self + 0x23c) & 0x40)) {
        *(int *)(self + 0x23c) |= 0x40;
        *(short *)(self + 0x20c) = 5;
        *(int *)(self + 0x214) = 1;
    }
    if (*(short *)(self + 0x20c) > 0) {
        *(short *)(self + 0x20c) = *(short *)(self + 0x20c) - 1;
    } else {
        *(short *)(self + 0x20c) = 0;
    }
    com_startJumpOp(op, self);
    if (*(short *)(self + 0x20c) == 0) {
        *(int *)(self + 0x214) = 1;
    }
    return 1;
}
/* com_startProjectileResponse 0x13D420, 160 bytes */
/* desc: Picks by weight between guarding and two roll actions as the answer to a projectile. */
void com_startProjectileResponse(char *o)
{
    switch (com_pickWeightedChoice(3, 3)) {
    case 0:
        *(int *)(o + 0x23c) |= 0x400;
        com_applyGuardInput(2, o);
        *(int *)(o + 0x238) &= ~0x40;
        break;
    case 1:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(3, o);
        break;
    case 2:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(4, o);
        break;
    }
}
/* com_getScriptOpGroup 0x13D4C0, 80 bytes */
/* desc: Returns the index of the opcode range in g_comOpGroupLast that contains a script byte. */
int com_getScriptOpGroup(int a)
{
    int i;
    int v = a & 0xff;

    for (i = 0; i < 20; i++) {
        if (v > g_comOpGroupLast[i] || v < 0) continue;
        break;
    }
    if (i == 20) i = 19;
    return i;
}
/* com_getScriptOpIndex 0x13D510, 48 bytes */
/* desc: Converts a script byte to its offset within its opcode group. */
int com_getScriptOpIndex(a, i)   /* K&R-style definition: its callers declare (int, int) and pass the opcode unmasked */
    unsigned char a;
    int i;
{
    if (i > 0) {
        return a - (g_3dcb6c[i] + 1);
    }
    return a;
}
/* permclean: removed the new_var alias, the unused q, the redundant parentheses and the one-letter names; kept: enemySide declared after enemy (declared first, enemy and enemySide swap s1/s5, 99.7%) */
int com_calcAiLevel(char *obj)
{
  int side;
  int compareRank;
  int difficulty;
  int skillStep;
  int timeRank;
  int healthRank;
  int matchupBonus;
  int table;
  int lost;
  int enemyLost;
  int enemy;
  int enemySide;
  unsigned char base;
  unsigned char *p;
  int level;

  enemy = side_getPointActor(*(int *)(obj + 0xdc));
  if (enemy == 0)
  {
    return 0;
  }
  enemySide = (*(unsigned int *)(enemy + 0xdc) & 0xc) >> 2;
  side = (*(unsigned int *)(obj + 0xdc) & 0xc) >> 2;
  difficulty = com_getDifficulty();
  skillStep = com_getSkillStep();
  healthRank = com_getHealthRank(obj);
  compareRank = com_getHealthCompareRank(obj);
  timeRank = com_getTimeRank();
  lost = com_getLostMemberCount(side);
  enemyLost = com_getLostMemberCount(enemySide);
  matchupBonus = com_getMatchupLevelBonus(obj, (char *)enemy);
  level = 0;

  table = com_getCommonParamTable(0);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + (difficulty + skillStep * 8));
  g_415c78 = *p;
  level += *p;

  table = com_getCommonParamTable(1);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + difficulty);
  g_415c80 = *p;
  level += *p;

  table = com_getCommonParamTable(2);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + timeRank);
  base = *p;
  g_415c88 = base;
  level += *p;
  g_415c88 = base + ((signed char *)p)[compareRank * 5];
  level += p[compareRank * 5];

  table = com_getCommonParamTable(3);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + healthRank);
  base = *p;
  g_415c90 = base;
  level += *p;
  g_415c90 = base + ((signed char *)p)[compareRank * 4];
  level += p[compareRank * 4];

  table = com_getCommonParamTable(4);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + (lost + enemyLost * 3));
  g_415c98 = *p;
  level += *p;

  level += matchupBonus;
  g_415ca0 = matchupBonus;
  if (level >= 16)
  {
    level = 15;
  }
  return level;
}
/* fun_0013d780 0x13D780, 96 bytes */
/* desc: Maps the actor's current health into one of four rank values. */
int com_getHealthRank(char *p)
{
    short v = actor_getHealth(*(unsigned int *)(p + 0xdc));
    if (v >= 84) {
        return 0;
    } else if (v >= 56) {
        return 1;
    } else if (v >= 28) {
        return 2;
    } else {
        return 3;
    }
}
/* fun_0013d7e0 0x13D7E0, 128 bytes */
/* desc: Returns 1 or 2 depending on whether the actor has more health than the opponent. */
int com_getHealthCompareRank(char *a)
{
    char *o;
    int v;

    o = (char *)side_getPointActor(*(int *)(a + 220));
    if (o == 0) {
        return 1;
    }
    v = (short)actor_getHealth(*(unsigned int *)(a + 220));
    if ((short)actor_getHealth(*(unsigned int *)(o + 220)) < v) {
        return 1;
    }
    return 2;
}
/* com_getTimeRank 0x13D860, 96 bytes */
/* desc: Maps the round timer value in g_415c60 into one of five rank values. */
int com_getTimeRank(void)
{
    if (g_415c60 >= 50) return 0;
    if (g_415c60 >= 40) return 1;
    if (g_415c60 >= 30) return 2;
    if (g_415c60 >= 20) return 3;
    return 4;
}
/* com_pickClassScript 0x13D8C0, 352 bytes */
/* desc: Picks the computer player's script class for where the actor is (ground, rising, falling), keeps it in comScriptClass
 * (0x40 rising, 0x80 falling) and returns one of the class's n entries of p at random. */
unsigned char com_pickClassScript(Actor *a, unsigned char *p)
{
    int where;
    int n;
    int unused;
    int r;
    int lv;

    if (!(a->flags490 & 0x2000)) {
        where = 0;
    } else if (a->velY < 0) {
        where = 2;
    } else {
        where = 1;
    }
    switch (where) {
    case 0:
        lv = com_rollGroundScriptClass();
        lv += g_415c68;
        if (lv < 0) {
            lv = 0;
        }
        if (lv >= 8) {
            lv = 7;
        }
        a->comScriptClass = lv;
        p += g_3dc750[lv];
        n = 4;
        break;
    case 1:
        lv = com_rollAirScriptClass();
        a->comScriptClass = lv;
        a->comScriptClass |= 0x40;
        p += g_3dc758[lv];
        n = 2;
        break;
    case 2:
        lv = com_rollAirScriptClass();
        a->comScriptClass = lv;
        a->comScriptClass |= 0x80;
        p += g_3dc760[lv];
        n = 2;
        break;
    }
    r = (int)((rand_unitFloat() * (float)n));
    p += r;
    return p[0];
}
