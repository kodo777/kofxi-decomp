/* NON-MATCHING best attempt: best 93.4% (parked tier 2026-12-12, 91.8 to 93.4, length now equal 3784). Fixes: icon tables are separate globals g_35c730/g_35c7f0 [][10] (target lui D_0035C7F0, +1.6%); t0&8 block stores g_4159a0[side] from charaId BEFORE the sd->b50 or-1 store (store order now exact); b05 branch reads sd->member[sd->b05 - 1].charaId (old code wrongly used side*32); else branch: v from pad(side,7) then a->ha |= v (gives target andi + or ha,call); n-switch source order case 0,1,2 (+8 bytes). default: in m00 switch had no effect. Rule D: in the n-switch target beql bc,2 / beql bc,1 are rule 2 moved slots (one predecessor, retargeted past b end), then beqz bc + nop and b end + nop are rule 3 (case-0 head blocked, end a label); ours emits beqzl bc to end and no default branch: ours folds case 0 into the fallthrough, target keeps an explicit default to end. m00 loop: target has an extra dead nop after case 2 (0x1327dc). Remaining: regalloc sd (target s0, ours s2), i, member ptr; q[i] not strength-reduced in m00 loop (target s1 +1); bc case 2 block target reloads lb g_35c4a0[k*3] for h4 and bd (ours CSEs); slt at vs slt v1 in the b05 vs h6 compare; or operand order in a2 from pad(side,7) | a->ha; gameMode 8 ternary layout (target li v1,8 before lbu, no b). Untried: n-switch with explicit default, q as incremented pointer, no_branch_likely / opt_repositioncode on top of rebuildconditionals */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define menu_colorFromButtons FUN_0013b150_shared_h
#define pad_getSlotInputPracticeSwap FUN_00171be0_shared_h
#define net_isLobbyTypeZero FUN_00342e90_shared_h
#define net_sendCharaSelect FUN_00350e10_shared_h
#define net_recvCharaSelect FUN_00350ff0_shared_h
#define Task Task_shared_h
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_CharaSelectMoveCursor FUN_00132290_shared_h
#define menu_colorFromButtons FUN_0013b150_shared_h
#define pad_getSlotInputPracticeSwap FUN_00171be0_shared_h
#define net_isLobbyTypeZero FUN_00342e90_shared_h
#define net_sendCharaSelect FUN_00350e10_shared_h
#define net_recvCharaSelect FUN_00350ff0_shared_h
#define Task Task_shared_h
#include "symbols.h"
#undef scene_CharaSelectMoveCursor
#undef menu_colorFromButtons
#undef pad_getSlotInputPracticeSwap
#undef net_isLobbyTypeZero
#undef net_sendCharaSelect
#undef net_recvCharaSelect
#undef Task
#undef menu_colorFromButtons
#undef pad_getSlotInputPracticeSwap
#undef net_isLobbyTypeZero
#undef net_sendCharaSelect
#undef net_recvCharaSelect
#undef Task
#include "../include/scene.h"

typedef struct { char pad[16]; void *data; } Task;
typedef struct { int i0; unsigned short h4, h6, h8, ha; unsigned char bc, bd, be, bf, b10, b11, b12, b13; short h14, h16; float f18; } TA;
typedef struct { signed char c0, c1; short h2, h4, h6, h8; } TEnt;
typedef struct { int count; char *ents; } EL;

#define CID ((unsigned char *)&g_sides[0].member[0].charaId)
#define T550 ((TEnt *)g_35c550)

extern unsigned char g_9f9720, g_9f9748;
extern unsigned int g_padBits;
extern unsigned char g_415998[], g_4159a0[], g_4159b0[];
extern unsigned short g_415980[];
extern unsigned short g_415960;
extern unsigned char g_415bf8;
extern signed char g_35c4a0[];
extern unsigned char g_35c730[][10], g_35c7f0[][10];
extern char s_35d840[];

extern unsigned short pad_getSlotInputPracticeSwap(int, int);
extern int scene_CharaSelectMoveCursor(int, int, int);
extern int menu_isCharaUnavailable(int, int, int);
extern int FUN_0014e3f0(int, int);
extern int pad_readButtons(int, int, int);
extern int net_isLobbyTypeZero(void);
extern int net_recvCharaSelect(void);
extern int net_sendCharaSelect(void);
extern unsigned char menu_colorFromButtons(unsigned short);
extern unsigned char FUN_0013b010(unsigned char, unsigned char);
extern void gfx_addSpriteEntry(EL *l, int a, int b, int c, float f0, float f1, float f2, int d, int e, int f, int g,
                         int s0, int s8, int s10, int s18, int s20, int i28, int i30, int i38, int i40);
extern void gfx_drawSpriteList(char *s, char *buf, int n, float x, float y, float z);

/* scene_CharaSelectCursorTask 0x1325D0, 3792 bytes */
#pragma push
#pragma opt_rebuildconditionals off
void scene_CharaSelectCursorTask(Task *task)
{
    char buf[584];
    EL l;
    TA *a;
    int side, i, n, off;
    Side *sd;
    unsigned short s1, a2, v;
    unsigned char t0;

    l.ents = buf;
    l.count = 0;
    a = (TA *)task->data;
    side = a->i0;
    off = side * 0x248;
    sd = &g_sides[side];

    if (((unsigned char *)&g_sides[0].b0a)[off] == 1) {
        t0 = sd->b50;
        if (t0 & 1) {
            if (t0 & 8) {
                g_4159a0[side] = sd->member[0].charaId;
                sd->b50 = t0 | 1;
                g_415bf8 |= (1 << side) & 0xFF;
                {
                    unsigned char *c = CID + off;
                    unsigned short *e3 = &g_415980[side * 3];
                    e3[0] = c[0];
                    e3[1] = c[32];
                    e3[2] = c[64];
                }
            } else {
                if (g_4159b0[side & 1] & 0x80) {
                    unsigned char *p;
                    unsigned short *e;
                    signed char *q;
                    int r = 11.0f * rand_unitFloat();
                    p = &g_415998[side];
                    e = &g_415980[side * 3];
                    *p = 0;
                    q = &g_35c4a0[r * 3];
                    for (i = 0; i < 3; i++) {
                        switch (sd->member[i].m00) {
                        case 0:
                            e[i] = sd->member[i].charaId;
                            break;
                        case 1:
                            *p = 1;
                            a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 4);
                            e[i] = a->h4;
                            break;
                        case 2:
                            *p = 2;
                            a->h4 = q[i];
                            e[i] = q[i];
                            break;
                        default:
                            break;
                        }
                    }
                    if (*p == 0)
                        sd->b50 |= 9;
                }
                {
                    unsigned short *e2 = &g_415980[side * 3];
                    g_4159a0[side] = e2[0];
                    a2 = pad_getSlotInputPracticeSwap(side, 2);
                    if (g_415960)
                        a2 = 0x100;
                    if (g_415bf8 & ~(1 << side) & 3)
                        a2 = 0x100;
                    if (a2 & 0xF00) {
                        g_415bf8 |= (1 << side) & 0xFF;
                        sd->b50 |= 9;
                        FUN_0014e3f0(0x138, 0);
                        {
                            unsigned char *c = CID + off;
                            e2[0] = c[0];
                            e2[1] = c[32];
                            e2[2] = c[64];
                        }
                    }
                }
            }
        } else if (sd->b05 <= a->h6) {
            g_4159a0[side] = sd->member[sd->b05 - 1].charaId;
            if (g_gameMode == 13) {
                int m = 1 << side;
                if (!(g_415bf8 & m) && net_sendCharaSelect()) {
                    g_415bf8 |= m & 0xFF;
                    sd->b50 |= 9;
                }
            } else {
                sd->b50 |= 9;
                g_415bf8 |= (1 << side) & 0xFF;
            }
        } else {
            s1 = pad_getSlotInputPracticeSwap(side, 1);
            if (!(g_gameMode == 7 && (g_padBits & 0xB01E00)) && !(g_gameMode == 13 && net_isLobbyTypeZero()) && (s1 & 0x2000)) {
                v = pad_getSlotInputPracticeSwap(side, 2);
                if (v & 1) {
                    if (a->bc != 0) a->bc = 0; else a->bc = 1;
                }
                if (v & 2) {
                    if (a->bc != 0) a->bc = 0; else a->bc = 1;
                }
                if (v & 0xC) {
                    if (a->bc != 0) {
                        a->bc = 0;
                    } else if (a->h6 == 0) {
                        if (g_93f35a == 1) a->bc = 1;
                        else if (g_93f35a == 3) a->bc = 1;
                        else a->bc = 2;
                    } else {
                        a->bc = 1;
                    }
                }
            }
            if (g_4159b0[side & 1] & 0x80) {
                a2 = (pad_getSlotInputPracticeSwap(side, 7) | a->ha);
                if (g_415960)
                    a2 = 0x100;
                if (g_gameMode == 7) {
                    if (side == g_9f9720 && (g_padBits & 0x901E00))
                        a2 &= 0xFF00;
                    if (side == g_9f9720 && (g_padBits & 0x200000)) {
                        a2 &= 0xFF00;
                        a->bc = 1;
                    }
                }
                switch (a->bc) {
                case 0:
                    s1 = a2;
                    if (s1 & 1) a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 0);
                    if (s1 & 2) a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 1);
                    if (s1 & 4) a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 2);
                    if (s1 & 8) a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 3);
                    if (s1 & 0xFF) {
                        if (a->h8 == 0) {
                            FUN_0014e3f0(0x125, 0);
                            a->h8 = 3;
                        }
                    }
                    a->bd = a->h4;
                    a->b10 = 0;
                    break;
                case 1:
                    if (!(a2 & 0x2000)) {
                        if (a2 & 0xFF) {
                            a->bc = 0;
                            if (g_gameMode == 13 && net_isLobbyTypeZero())
                                a->bc = 1;
                        }
                    }
                    FUN_0014e3f0(0x125, 0);
                    a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 4);
                    a->bd = a->h4;
                    a->b10 = 1;
                    break;
                case 2:
                    if (!(a2 & 0x2000)) {
                        if (a2 & 0xFF) {
                            a->bc = 0;
                            if (g_gameMode == 13 && net_isLobbyTypeZero())
                                a->bc = 1;
                        }
                    }
                    FUN_0014e3f0(0x125, 0);
                    {
                        int k = 11.0f * rand_unitFloat();
                        a->h4 = g_35c4a0[k * 3];
                        a->bd = g_35c4a0[k * 3];
                        a->be = g_35c4a0[k * 3 + 1];
                        a->bf = g_35c4a0[k * 3 + 2];
                        a->b10 = 2;
                        a->b11 = 2;
                        a->b12 = 2;
                    }
                    break;
                }
                a->ha = 0;
            } else {
                v = pad_getSlotInputPracticeSwap(side, 7);
                a->ha |= v;
            }

            switch (a->bc) {
            case 0: n = 1; break;
            case 1: n = 1; break;
            case 2: n = 3; break;
            }

            s1 = pad_getSlotInputPracticeSwap(side, 2);
            if (g_415960)
                s1 = 0x100;
            for (i = 0; i < n; i++) {
                a->h4 = (&a->bd)[i];
                if ((s1 & 0xCF00) && !menu_isCharaUnavailable(side, a->h4, 1)) {
                    s1 = pad_getSlotInputPracticeSwap(side, 1);
                    if (g_415960)
                        s1 = 0x100;
                    s1 &= 0xDFFF;
                    if (pad_readButtons(g_gameMode == 8 ? g_9f9748 : side, 1, 0x400))
                        s1 |= 0x2000;
                    {
                        unsigned char r = menu_colorFromButtons(s1);
                        unsigned char *m = (unsigned char *)sd;
                        unsigned char w;
                        m[0x151 + a->h6 * 32] = 255;
                        w = FUN_0013b010(a->h4, r);
                        g_415980[side * 3 + a->h6] = a->h4;
                        m[0x150 + a->h6 * 32] = a->h4;
                        m[0x151 + a->h6 * 32] = w;
                        m[0x152 + a->h6 * 32] = w;
                        m[0x14C + a->h6 * 32] = (&a->b10)[i];
                        a->h6++;
                    }
                }
            }
            for (i = 0; i < n; i++) {
                short *s2;
                a->h4 = (&a->bd)[i];
                if (T550[a->h4].c0 == -1)
                    s2 = (short *)g_35c7f0[a->h4];
                else
                    s2 = (short *)g_35c730[a->h4];
                a->h14 = T550[a->h4].h2;
                a->h16 = T550[a->h4].h4;
                switch (side) {
                case 0:
                    if (a->b13 & 8)
                        gfx_addSpriteEntry(&l, 3, -11, -11, 0.0f, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64, 64, -1, -1, -1, -1);
                    else
                        gfx_addSpriteEntry(&l, 4, -11, -11, 0.0f, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64, 64, -1, -1, -1, -1);
                    gfx_addSpriteEntry(&l, 0, -7, -7, 0.03f, 1.0f, 1.0f, (unsigned short)s2[0], (unsigned short)s2[1], 56, 56, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
                    break;
                case 1:
                    if (a->b13 & 8)
                        gfx_addSpriteEntry(&l, 5, -11, -11, 0.0f, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64, 64, -1, -1, -1, -1);
                    else
                        gfx_addSpriteEntry(&l, 6, -11, -11, 0.0f, 1.0f, 1.0f, 0, 0, 64, 64, 0, 0, 0, 64, 64, -1, -1, -1, -1);
                    gfx_addSpriteEntry(&l, 0, -7, -7, 0.03f, 1.0f, 1.0f, (unsigned short)s2[0], (unsigned short)s2[1], 56, 56, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                    break;
                }
                gfx_drawSpriteList(s_35d840, buf, l.count, (float)a->h14, (float)a->h16, a->f18);
            }
            a->h4 = a->bd;
            g_4159a0[side] = a->h4;
            g_415bf8 &= ~(1 << side) & 0xFF;
            g_415998[side] = a->bc & 3;
            if (s1 & 0xCF00) {
                if (T550[a->h4].c0 != -1)
                    FUN_0014e3f0(0x138, 0);
                else if (g_415960 == 0)
                    FUN_0014e3f0(0x127, 0);
                a->h4 = scene_CharaSelectMoveCursor(side, a->h4, 5);
                a->bd = a->h4;
            }
        }
    } else {
        if (g_gameMode == 13) {
            int m = 1 << side;
            if (!(g_415bf8 & m) && net_recvCharaSelect())
                g_415bf8 |= m & 0xFF;
        } else {
            g_415bf8 |= (1 << side) & 0xFF;
        }
    }
    if (a->h8)
        a->h8--;
    a->b13++;
}
#pragma pop
