/* NON-MATCHING best attempt: no new gain: unsigned short/unsigned int pad types and dead_assignments off keep 95.7-97.5% (int pad base still 97.5). */
/* NON-MATCHING best attempt: best 97.5% (was 96.6%): splitting pointer p = g_charTbl; p += a * 279; changed address/register scheduling; target-first block closer (11 diffs, remaining andi after call + a0/a2 g_charTbl scheduling). 2026-12-19 tried p split, scene after p, char* offset, index form all else 96.57. */
#include "symbols.h"

extern unsigned short g_charTbl[];
extern unsigned short pad_readButtons(int, int, int);
extern unsigned short pad_mapKeyConfigButtons(int, int);
extern unsigned short practice_drawInputDisplay(int, int);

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
    int scene;

    if (g_gameMode == 14 && a != 0)
        return;
    if (a >= 2)
        return;
    pad = pad_readButtons(a, 1, 0);
    scene = g_sceneId;
    p = g_charTbl;
    p += a * 279;
    if (scene == 0x303) {
        if (g_gameMode == 14) {
            out = pad_mapKeyConfigButtons(g_9e9480, (unsigned short)pad);
            out = practice_drawInputDisplay(g_9e9480, out);
        } else {
            out = pad_mapKeyConfigButtons(a & 0xFF, (unsigned short)pad);
            out = practice_drawInputDisplay(a, out);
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
