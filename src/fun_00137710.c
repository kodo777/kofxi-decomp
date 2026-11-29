#include "symbols.h"

typedef struct Pick {
    unsigned char side;
    signed char sel;
    signed char lock;
} Pick;

typedef struct PickTask {
    char pad[0x10];
    Pick *pick;
} PickTask;

extern PickTask *g_415c28[];
extern unsigned short g_415960;
extern unsigned char g_4159a0[];
extern int pad_getSlotInput(int a, int b);
extern void FUN_0014e3f0(int a, int b);

/* scene_LeaderSelectCursorTask 0x137710, 1168 bytes */
/* desc: task created as LSelCorsol1P/2P; moves and confirms the leader cursor */
void scene_LeaderSelectCursorTask(PickTask *task)
{
    int tbl[3][2] = { { 1, 2 }, { 0, 2 }, { 0, 1 } };
    unsigned short pad;
    unsigned short pad2;
    Pick *p;
    Side *s;
    int t;

    p = task->pick;
    s = &g_sides[p->side];

    if (p->lock >= 0) {
        if (s->b0a == 1) {
            if (!(s->b50 & 2)) {
                if (g_gameMode == 8) {
                    if (p->side == g_9e9748) {
                        pad = pad_getSlotInput(p->side, 2) & 0xFFFF;
                        pad2 = pad_getSlotInput(p->side, 1) & 0xFFFF;
                    } else if (g_415c28[p->side ^ 1]->pick->lock != 0) {
                        pad = pad_getSlotInput(p->side ^ 1, 2) & 0xFFFF;
                        pad2 = pad_getSlotInput(p->side ^ 1, 1) & 0xFFFF;
                    } else {
                        pad = 0;
                        pad2 = 0;
                    }
                } else {
                    pad = pad_getSlotInput(p->side, 2) & 0xFFFF;
                    pad2 = pad_getSlotInput(p->side, 1) & 0xFFFF;
                }
                if (g_415960 != 0)
                    pad = 0x100;
                t = pad & 0xFFFF;
                if (t & 0x1F00) {
                    s->b50 |= 2;
                    s->b01 = p->sel;
                    FUN_0014e3f0(0x138, 0);
                    if (pad2 & 0xFFFF & 0x2000)
                        s->b02 = 1;
                    return;
                } else {
                    if (t & 1) {
                        p->sel--;
                        FUN_0014e3f0(0x125, 0);
                    } else if (t & 2) {
                        p->sel++;
                        FUN_0014e3f0(0x125, 0);
                    } else if (pad2 & 0xFFFF & 0x2000) {
                        t = 2.0f * rand_unitFloat();
                        p->sel = tbl[p->sel][t];
                        FUN_0014e3f0(0x125, 0);
                    }
                    if (p->sel < 0)
                        p->sel = g_sides[p->side].b05 - 1;
                    if (p->sel >= g_sides[p->side].b05)
                        p->sel = 0;
                    g_4159a0[p->side] = p->sel;
                    return;
                }
            } else if (g_gameMode == 0xD) {
                if (p->lock != 1 && net_sendLeaderSelect() != 0) {
                    p->lock = 1;
                    g_4159a0[p->side] = p->sel = s->b01;
                }
            } else {
                p->lock = 1;
                g_4159a0[p->side] = p->sel = s->b01;
            }
            return;
        } else if (g_gameMode == 0xD) {
            if (p->lock != 1 && net_recvLeaderSelect() != 0) {
                p->lock = 1;
                g_4159a0[p->side] = p->sel = s->b01;
            }
        } else {
            if (p->lock == 0) {
                if (g_sides[p->side].b05 != 1)
                    s->b01 = (int)(6.0f * (3.0f * rand_unitFloat())) % 3;
                else
                    s->b01 = 0;
            }
            p->lock = 1;
            g_4159a0[p->side] = p->sel = s->b01;
        }
    }
}
