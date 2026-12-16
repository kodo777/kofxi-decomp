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
    if (*(unsigned short *)(p + 0x226) > 0x64) {
        *(int *)(p + 0x214) = 1;
        return 1;
    }
    return 0;
}
