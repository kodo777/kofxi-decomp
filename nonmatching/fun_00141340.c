/* NON-MATCHING best attempt: best 99.9%: only the final compare differs. New this round: ternary/if-else with > 0x64 and s0 = store = 1 give the right lhu v0 / slti at / bnezl at,end + move v0,zero but leave an extra b end after the sw (99.1%, 460 bytes); goto to the s0==1 return-0 block with !(x > 0x64) gives the exact shape and size (456 bytes, slti at) but bnez at goes to that block (0x141420) instead of being chained to the epilogue as bnezl with the delay copied (98.9%); with < 0x65 the goto gives slti v0. && form: slti/xori/sltu. Next: find why CW chains the target's branch through the b end;move v0,zero block (maybe a plain return 0 nested as if (s0 != 1) {...} return 0;) */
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
