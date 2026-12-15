/* NON-MATCHING best attempt: best 99.9% (seed, objdiff 99.3%): unchanged. New this round (2026-12-15): goto-to-s0==1 return block makes all registers match (lhu v0) but bnez lands on 0x141420 with nop (that block's own b is already filled with move v0,zero, so first insn is a branch), 98.9%; adding a second goto from the 0x20c early return breaks the prologue (move s1,a2 lost, 96.6%); explicit 'if (s0 != 1) goto rest; ret0: return 0; rest:' same 98.9% (explain still lists the ret0 block with one predecessor: fallthrough not counted); nested if (s0 != 1){...} return 0: 99.1%-ish layout broken; if/else r=1/r=0 again 99.1% (+1 b to next insn); opt_repositioncode on with if/else: 61%. Remaining idea: a separate return-0 block (move v0,zero; b end) with 2 branch preds that becomes dead after the copy, laid out not between the sw block and the epilogue */
#include "symbols.h"

extern int com_isScriptOpInGroup(int a, int i);
extern int com_getNextOpTriggerType(char *a);
extern void com_prestartNextAction(char *a);
extern int com_hasShiftPartner(int a);

int com_checkInputOpDone(int a0, int a1, char *p)
{
    int s0;
    int f;
    if (*(short *)(p + 0x20c) != 0) {
        return 0;
    }
    s0 = com_getNextOpTriggerType(p);
    if (com_isScriptOpInGroup(((unsigned char *)*(int *)(p + 0x208))[1], 6) ||
        com_isScriptOpInGroup(((unsigned char *)*(int *)(p + 0x208))[0], 6)) {
        *(short *)(p + 0x20c) = 0;
        *(int *)(p + 0x214) = 0;
        *(int *)(p + 0x238) = 0;
        return 2;
    }
    f = *(int *)(p + 0x490);
    if (!(f & 2) && !(f & 0x2000)) {
        *(short *)(p + 0x248) = 0;
        *(short *)(p + 0x24a) = 0;
        f = *(int *)(p + 0x238);
        if (!(f & 0x80)) {
            *(int *)(p + 0x214) = 1;
        } else if (f & 0x200) {
            *(int *)(p + 0x214) = 1;
        } else {
            *(int *)(p + 0x214) = 0;
            *(int *)(p + 0x220) = 1;
        }
        return 2;
    }
    if (s0 == 1) {
        return 0;
    }
    f = *(int *)(p + 0x238);
    if ((f & 0x80) && (f & 0x4000)) {
        *(int *)(p + 0x214) = 0;
        *(int *)(p + 0x220) = 1;
        *(short *)(p + 0x22a) = *(short *)(p + 0x228);
        *(short *)(p + 0x228) = 0;
        return 2;
    }
    if (*(unsigned char *)(p + 0x282) != 0) {
        com_prestartNextAction(p);
    } else if (*(unsigned char *)(p + 0x281) & 0x10) {
        com_prestartNextAction(p);
    } else {
        f = *(int *)(p + 0x494);
        if ((f & 0x20000) && (f & 0x08000000) && com_hasShiftPartner((int)p) != 0) {
            *(int *)(p + 0x23c) |= 0x10000;
            com_prestartNextAction(p);
        }
    }
    s0 = 0;
    if (*(unsigned short *)(p + 0x226) > 0x64) {
        *(int *)(p + 0x214) = 1;
        s0 = 1;
    }
    return s0;
}
