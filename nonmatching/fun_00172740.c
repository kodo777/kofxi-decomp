/* NON-MATCHING best attempt: best 96.6%: early return; at top (mode==14&&a!=0, a>=2), after net_exchangeInputFrame and after tail p[5]=p[2] keeps CW's dead branch-likely copies (94.2->96.6, length now equal; tip 'return keeps dead copies'). Only left: andi v1,v0,0xffff right after jal and lui/lhu g_sceneId scheduled before sll a0,a3,3 (ours: andi+lhu after addu). Tried this round: #pragma no_branch_likely on (layout right, loses all beqzl), opt_repositioncode on (40%). Next: pad/p computation order, p via char* offset, g_sceneId into a local before p */
#include "symbols.h"

extern unsigned short g_charTbl[];
extern unsigned short FUN_001a3420(int, int, int);
extern unsigned short pad_mapKeyConfigButtons(int, int);
extern unsigned short FUN_0033b4f0(int, int);

/* FUN_00172740 0x172740, 720 bytes
 * best 96.6% (2026-11-25): early `return;`s (top, after net_exchangeInputFrame, tail p[5]=p[2]) keep CW's dead
 * branch-likely copies, so length and branches match. Left: target schedules `andi v1,v0,0xffff` right
 * after the jal and `lui/lhu g_sceneId` before `sll a0,a3,3`; ours puts andi and the lhu after the addu.
 * Tried: no_branch_likely on (length right but loses beqzl), opt_repositioncode on (40%). */
void FUN_00172740(int a)
{
    unsigned short out = 0;
    unsigned short *p;
    int pad;

    if (g_gameMode == 14 && a != 0)
        return;
    if (a >= 2)
        return;
    pad = FUN_001a3420(a, 1, 0);
    pad &= 0xFFFF;
    p = g_charTbl + a * 279;
    if (g_sceneId == 0x303) {
        if (g_gameMode == 14) {
            out = pad_mapKeyConfigButtons(g_9e9480, (unsigned short)pad);
            out = FUN_0033b4f0(g_9e9480, out);
        } else {
            out = pad_mapKeyConfigButtons(a & 0xFF, (unsigned short)pad);
            out = FUN_0033b4f0(a, out);
        }
    } else {
        if (pad & 0x10) out |= 1;
        if (pad & 0x40) out |= 2;
        if (pad & 0x80) out |= 4;
        if (pad & 0x20) out |= 8;
        if (pad & 0x4000) out |= 0x200;
        if (pad & 0x2000) out |= 0x800;
        if (pad & 0x8000) out |= 0x100;
        if (pad & 0x1000) out |= 0x400;
        if (pad & 0x800) out |= 0x1000;
        if (pad & 8) out |= 0x2000;
        if (pad & 0x200) out |= 0x4000;
        if (pad & 0x100) out |= 0x8000;
    }
    if (g_9e9478 & 0xFE000000) {
        if (g_9e9480 == a)
            net_exchangeInputFrame(&out);
        return;
    }
    p[1] = p[2];
    p[2] = out;
    p[3] = p[2] & (p[1] ^ p[2]);
    p[4] = p[1] & (p[1] ^ p[2]);
    p[6] = 0;
    if ((p[3] | p[4]) != 0) {
        p[0x110] = 16;
        p[0x111] = 0;
    }
    if (p[0x111] == 0) {
        p[5] = p[2];
        return;
    }
    p[5] = 0;
}
