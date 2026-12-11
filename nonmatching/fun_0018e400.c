/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order swap7 gives 93.42% (was 93.28% as saved); best 93.5%: #pragma push/opt_dead_code off/pop + no r init (r = 0 only in an else of if(p)) + mask &= (unsigned short)bit fixes s8/r, frame, the mask loop and the final w&mask test (89.8->93.5). Remaining: first loop not rotated (ours b to bottom test, target blez n guard with b&0x200 hoisted to s7 and lhu w duplicated in preheader), so w&0x3f lands in s7 around the 0x18a0e0/0x18a010 calls; a/c param regs swapped (target a->s0 then mask, c->s1); 8 extra bytes (2 nops). Next: a loop shape or pragma (opt_loop_invariants/opt_rotateloops interplay with opt_dead_code off) that rotates the first loop */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_getPadSlot FUN_00171ab0_shared_h
#define side_getOpponentTeamId FUN_0018a0e0_shared_h
#include "symbols.h"
#undef actor_getPadSlot
#undef side_getOpponentTeamId
extern unsigned short *actor_getCharBattleTable(int a, int b);
extern int actor_getPadSlot(int a);
extern unsigned short pad_getSlotInput(int a, int b);
extern unsigned char side_getOpponentTeamId(int a);
extern char *side_getPointActor(int a);

#pragma push
#pragma opt_dead_code off
unsigned char FUN_0018e400(int a, int b, int c)
{
    unsigned short mask;
    unsigned char flag;
    signed char list[5];
    unsigned short *p;
    int n;
    unsigned char r;
    unsigned short w;
    unsigned char ok;
    int i;

    mask = pad_getSlotInput(actor_getPadSlot(b), 1) & 0xf00;
    switch (a & 0xff) {
    case 0:
        p = actor_getCharBattleTable(c & 0xff,7);
        flag = 0;
        break;
    case 1:
        p = actor_getCharBattleTable(c & 0xff,8);
        flag = 0;
        break;
    case 2:
        p = actor_getCharBattleTable(c & 0xff,9);
        flag = 1;
        break;
    case 3:
        p = actor_getCharBattleTable(c & 0xff,10);
        flag = 0;
        break;
    }
    if (p) {
        n = *p++;
        for (i = 0; i < n; i++) {
            w = *p++;
            ok = 0;
            if (!(w & 0x8000) || (b & 0x200)) {
                switch ((w >> 6) & 3) {
                case 0: ok = 1; break;
                case 1:
                    if ((w & 0x3f) == side_getOpponentTeamId(b)) ok = 1;
                    break;
                case 2:
                    if ((w & 0x3f) == *(unsigned short *)(side_getPointActor(b) + 0xea)) ok = 1;
                    break;
                case 3: ok = 1; break;
                }
                if (ok) break;
            }
        }
        if (i >= n)
            return 0;
        if (!flag) mask = 0;
        if (mask) {
            for (i = 0; i < 4; i++) {
                int bit = 0x100 << i;
                if (mask & bit) {
                    r = i;
                    mask &= (unsigned short)bit;
                }
            }
            if (!(w & mask))
                r = 0;
        } else {
            unsigned char cnt = 0;
            for (i = 0; i < 5; i++) {
                list[i] = -1;
                if (w & (0x100 << i))
                    list[cnt++] = i;
            }
            r = list[(unsigned char)(cnt * rand_unitFloat())];
        }
    } else {
        r = 0;
    }
    return r;
}
#pragma pop
