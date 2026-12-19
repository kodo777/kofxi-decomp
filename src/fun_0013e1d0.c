#include "symbols.h"
#include "port.h"
extern unsigned char tbl_3dc870[];
extern unsigned char g_3dc970[];
extern char *g_415ca8;
extern unsigned char *com_getDecisionTable(int a, int b);
extern float rand_unitFloat(void);
extern int actor_isAnimEnd(void *p);
extern char *side_getPointActor(int p);
int com_getThreatRangeLimit(int a0, char *a1);
int com_rollDecision(unsigned char *a);
int com_pickWeightedChoice(int a, int n);
int com_pickJumpResponseType(unsigned char *p);
int com_getScriptWaitFrames(int a);
unsigned char com_getGuardDecisionTime(void);
unsigned char com_getReactionScriptId(char *a);
int com_getOpponentMoveId(char *a);
unsigned char com_getMoveRangeLimit(int a);

/* com_getThreatRangeLimit 0x13E1D0, 48 bytes */
/* desc: Looks up the range-band limit for the attacker's current move id, defaulting to 3. */
int com_getThreatRangeLimit(int a0, char *a1)
{
    int v = tbl_3dc870[*(unsigned char *)(a1 + 516)];
    if (v == 0) {
        v = 3;
    }
    return v;
}
/* com_rollDecision 0x13E200, 128 bytes */
/* desc: Random yes/no check against the probability byte for a decision category at the current AI level. */
int com_rollDecision(unsigned char *a)
{
    unsigned char *p = com_getDecisionTable(255, 0);
    if (p == 0) {
        return 0;
    }
    p += (int)a + g_415cc0 * 9;
    return (int)*p >= (int)(256.0f * rand_unitFloat());
}
/* com_pickWeightedChoice 0x13E280, 192 bytes */
/* desc: Picks one of n choices by weighted random from an AI data table row for the current AI level. */
int com_pickWeightedChoice(int a, int n)
{
    unsigned char *p;
    int sum, t, i;

    p = com_getDecisionTable(255, a);
    if (p == 0) {
        return 0;
    }
    p += g_415cc0 * n;
    t = (int)(256.0f * rand_unitFloat());
    sum = 0;
    i = 0;
    if (n > 0) {
        do {
            sum += *p;
            if (sum >= t) {
                break;
            }
            i++;
            p++;
        } while (i < n);
    }
    if (i >= n) {
        i = n - 1;
    }
    return i;
}
/* com_pickJumpResponseType 0x13E340, 256 bytes */
/* desc: Picks the jump response to an incoming attack (0 jump up, 1 jump forward, 2 super jump up, 3 super jump forward) by random
 * weights chosen from the attacker's move class. */
int com_pickJumpResponseType(unsigned char *p)
{
    int w[4];
    int sum;
    int i;
    int r;

    int t = g_3dc970[p[0x204]];
    switch (t) {
    case 1:
        w[1] = 86; w[0] = 40; w[3] = 90; w[2] = 40;
        break;
    default:
    case 2:
        w[0] = 64; w[1] = 64; w[2] = 64; w[3] = 64;
        break;
    case 3:
        w[0] = 72; w[2] = 72; w[1] = 56; w[3] = 56;
        break;
    }
    sum = 0;
    r = (int)(256.0f * rand_unitFloat());
    for (i = 0; i < 4; i++) {
        sum += w[i];
        if (sum >= r) break;
    }
    if (i >= 4) i = 3;
    return i;
}
/* com_getScriptWaitFrames 0x13E440, 176 bytes */
/* desc: Converts a wait operand into a frame count, randomised for the higher operand values. */
int com_getScriptWaitFrames(int a)
{
    int r;
    if (a < 30) {
        return a + 1;
    }
    if (a < 36) {
        return (a - 30) * 10 + ((int)(9.0f * rand_unitFloat()) + 1);
    }
    r = (int)(30.0f * rand_unitFloat()) + 1;
    if (a == 36) {
        r += 30;
    }
    return r;
}
/* com_getGuardDecisionTime 0x13E4F0, 80 bytes */
/* desc: Reads the guard decision timer length for the current AI level from the AI data table. */
unsigned char com_getGuardDecisionTime(void)
{
    unsigned char *p = com_getDecisionTable(255, 0);
    if (p == 0) {
        return 0;
    }
    {
        int off = g_415cc0 * 9 + 8;
        return *(unsigned char *)((int)p + off);
    }
}
/* com_getReactionScriptId 0x13E540, 160 bytes */
/* desc: Chooses the id used to select a script from the opponent's move, returning 0xFF when none applies. */
unsigned char com_getReactionScriptId(char *a)
{
    int r;
    if (*(unsigned int *)(a + 0x23c) & 0x10) {
        r = ((unsigned char *)g_415ca8)[0x204];
        if (r >= 0x97 && r < 0x99) {
            r = (unsigned char)com_getOpponentMoveId(a);
        }
    } else {
        r = (unsigned char)com_getOpponentMoveId(a);
    }
    if (r == 0xF5 && actor_isAnimEnd(a + 0x268) == 0) {
        r = 0xFF;
    }
    return r;
}
/* com_getOpponentMoveId 0x13E5E0, 192 bytes */
/* desc: Returns the opponent's current move id, with special cases and a height-range filter. */
int com_getOpponentMoveId(char *a)
{
    char *o;
    int r;
    int c;

    o = side_getPointActor(*(int *)(a + 220));
    if (o != 0) {
        if (*(unsigned int *)(a + 568) & 0x20) {
            c = *(unsigned char *)(a + 516);
            if (c >= 160 && c < 170) {
                r = c + 80;
            } else if (c == 21) {
                r = 253;
            } else {
                r = *(unsigned char *)(o + 516);
            }
        } else {
            r = *(unsigned char *)(o + 516);
            c = com_isTargetInHeightRange(a);
            if (c == 0 && !(*(unsigned int *)(o + 1172) & 1)) {
                *(int *)(a + 520) = 0;
                return c;
            }
        }
        return r & 0xff;
    }
    /* port: o == 0 falls off with v0 = o = 0 (beqzl s0 to the epilogue, 0x13E604) */
    PORT_RETURN(0)
}
/* com_getMoveRangeLimit 0x13E6A0, 32 bytes */
/* desc: Returns the range-band limit table entry for a move id. */
unsigned char com_getMoveRangeLimit(int a)
{
    return tbl_3dc870[a & 0xff];
}
