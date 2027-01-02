#include "symbols.h"
extern unsigned int D_364D00[];
/* NON-MATCHING best attempt: best 99.9% (with calib row 0x364D24 D_364D24, removed when parked: re-add it first).
   #pragma opt_dead_assignments off (push/pop) fixed the scheduling; `v[1].y += 1.0f` fixed add.s (y1+1.0f / 1.0f+y1 did not).
   Left: t in r12 (target t0) vs r8 (a4); madd.s fs/ft swapped (target d*frac: fs=sub.s result f2).
   Lerp operand orders x0+d*frac, frac*d+x0, d*frac+x0 all give the same madd.s. */
extern unsigned int D_364D20[];
extern unsigned int D_364D24[];
#include "scene.h"
extern unsigned char g_9bd9d8;
/* the sprite entry list gfx_addSpriteEntryEx appends to (EntList in its definition): count, entry buffer */
typedef struct { int count; void *ptr; } Bat190f30;
typedef struct {
    char unk0[1260];
    short h4ec;
    short h4ee;
} Hitgauge190f30;
extern unsigned char g_9bda50;
extern short g_9bd9b8;
extern signed char g_9bcec8;
extern unsigned char g_9bcec0;
extern short g_364ca0[][9];
extern char s_364290[];
#include "../include/scene.h"
extern unsigned int g_411d18;
#define B7 (*(unsigned char *)((char *)&g_sides[0].b07 + side * 0x248))
#define B8 (*(unsigned char *)((char *)&g_sides[0].b08 + side * 0x248))
#define B9 (*(unsigned char *)((char *)&g_sides[0].b09 + side * 0x248))
#include "task.h"
#include "settings.h"
extern int director_isCtrlDone(int a, int b);
extern void side_clampStockGauge(int a, int b, unsigned char c);
void *side_getMemberField10(int side, int m);
void gfx_addSpriteEntryEx(Bat190f30 *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w, short h, unsigned short a4, unsigned short a5, unsigned char a6, float sx, float sy, unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy, short a76, short a80, short a84, short a88, int a92);
void gfx_drawSpriteList(void *tex, void *v, int n, float x, float y, float z);
void pause_open();
extern int director_isCtrlActive(int a, int b);
void hud_drawPowerGaugeBar(int side);
void hud_drawSkillGaugeBar(int i);
void hud_drawStunGaugeBar(int i);
void hud_hpBarCtrlTask(Task *t);
void hud_stockCtrlTask(Task *arg);
void hud_killStockCtrls(int a);
void hud_sideGaugeBarsTask(Task *t);
void hud_powerSkillGaugeBarsTask(Task *t);
int actor_getDamageLevel(int dmg);
short hud_getTimerTiltAmount(unsigned id, int v);
void hud_timerTask(Task *t);
void scene_GamePlayStartCtrlTask(Task *t);
void hud_sideMessageTask(Task *t);
void hud_showSideMsgFlag20(int a);
void hud_showSideMsgFlag80(int a);
void hud_showSideMsgFlag100(int a);
void hud_showSideMsgFlag4(int a);
void hud_showSideMsgFlag8(Task *t);
void hud_showSideMsgFlag10(Task *t);
void hud_showSideMsgFlag1(Task *t);
void hud_showSideMsgFlag2(Task *t);
void hud_showSideMsgFlag40(Task *t);
void FUN_00191d00(Task *t);
void hud_koMessageTask(Task *t);
void hud_roundWinnerTask(Task *t);
void hud_syncComboTaskPause(HudCtrlWork *w);
void hud_hitComboTask(Task *t);
int hud_isVersusMode(void);
void hud_sideInfoTask(Task *t);

/* hud_drawPowerGaugeBar 0x18FCC0, 496 bytes */
/* desc: Draws a side's power gauge bar: the partial stock over the colour of the stocks already filled. */
void hud_drawPowerGaugeBar(int side)
{
    PolyVtx pv[8];
    int i;
    float frac;
    float w;
    int n;

    w = g_bc7_0[side].gauge[0].v[2].x - g_bc7_0[side].gauge[0].v[0].x;
    n = g_sides[side].i38 / 112;
    frac = (float)(g_sides[side].i38 % 112) / 112.0f;
    pv[0].x = g_bc7_0[side].gauge[0].v[0].x;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_bc7_0[side].gauge[0].v[2].x;
    pv[7].x = pv[6].x;
    pv[0].y = g_bc7_0[side].gauge[0].v[0].y;
    pv[1].y = g_bc7_0[side].gauge[0].v[1].y;
    if (g_9cb280 == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_bc7_0[side].gauge[0].v[0].z;
    }
    pv[0].col = (D_364D00 + 1)[n];
    pv[0].col |= g_bc7_0[side].gauge[0].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = D_364D00[n];
    if (n) {
        pv[4].col |= g_bc7_0[side].gauge[0].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    gfx_drawWorldPolygon(pv, 8, 1);
}
/* hud_drawSkillGaugeBar 0x18FEB0, 528 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Draws a side's skill gauge bar: the partial stock over the colour of the stocks already filled, blinking when two stocks
 * are full. */
void hud_drawSkillGaugeBar(int i)
{
  PolyVtx v[8];
  int t = g_sides[i].i3c;
  int idx = t / 112;
  float x0 = g_bc7_0[i].gauge[1].v[0].x;
  float x1 = g_bc7_0[i].gauge[1].v[2].x;
  float xm;
  float y0;
  float y1;
  float z;
  unsigned int c1;
  unsigned int h;
  v[0].x = x0;
  v[6].x = x1;
  v[7].x = x1;
  xm = x0 + ((x1 - x0) * (y1 = ((float) (t % 112)) / 112.0f));
  v[1].x = x0;
  v[2].x = xm;
  v[3].x = xm;
  v[4].x = xm;
  v[5].x = xm;
  v[0].y = g_bc7_0[i].gauge[1].v[0].y;
  y1 = g_bc7_0[i].gauge[1].v[1].y;
  v[1].y = y1;
  if (g_9cb280 == 1)
  {
    v[1].y += 1.0f;
  }
  y0 = v[0].y;
  y1 = v[1].y;
  z = g_bc7_0[i].gauge[1].v[0].z;
  v[2].y = y0;
  v[3].y = y1;
  v[4].y = y0;
  v[5].y = y1;
  v[6].y = y0;
  v[7].y = y1;
  v[0].z = z;
  v[1].z = z;
  v[2].z = z;
  v[3].z = z;
  v[4].z = z;
  v[5].z = z;
  v[6].z = z;
  v[7].z = z;
  if ((idx >= 2) && (g_9bda70 & 1))
  {
    idx = 4;
  }
  c1 = D_364D24[idx];
  h = g_bc7_0[i].gauge[1].alpha << 24;
  v[0].col = c1 | h;
  v[1].col = v[0].col;
  v[2].col = v[0].col;
  v[3].col = v[0].col;
  v[4].col = D_364D20[idx];
  if (idx != 0)
  {
    v[4].col |= h;
  }
  v[5].col = v[4].col;
  v[6].col = v[4].col;
  v[7].col = v[4].col;
  gfx_drawWorldPolygon(v, 8, 1);
}
#pragma pop
/* hud_drawStunGaugeBar 0x1900C0, 560 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Draws a side's stun gauge bar for its active member, blinking red and white once the gauge is nearly empty. */
void hud_drawStunGaugeBar(int i)
{
    PolyVtx v[8];
    int p = i * 0x248;
    float x0 = g_bc11_0[i].v[0].x;
    short s = *(short *)((char *)&g_sides[0].member[0].stunGauge + p
                         + *((unsigned char *)&g_sides[0].b28 + p) * 0x20);
    float x1 = g_bc11_0[i].v[2].x;
    float xm;
    float y0;
    float y1;
    float z;

    v[0].x = x0;
    v[6].x = x1;
    v[7].x = x1;
    xm = x1 - x0;
    xm = x0 + (xm * (s / 112.0f));
    v[1].x = x0;
    v[2].x = xm;
    v[3].x = xm;
    v[4].x = xm;
    v[5].x = xm;
    v[0].y = g_bc11_0[i].v[0].y;
    y1 = g_bc11_0[i].v[1].y;
    v[1].y = y1;
    if (g_9cb280 == 1) {
        v[1].y += 1.0f;
    }
    y0 = v[0].y;
    y1 = v[1].y;
    z = g_bc11_0[i].v[0].z;
    v[2].y = y0;
    v[3].y = y1;
    v[4].y = y0;
    v[5].y = y1;
    v[6].y = y0;
    v[7].y = y1;
    v[0].z = z;
    v[1].z = z;
    v[2].z = z;
    v[3].z = z;
    v[4].z = z;
    v[5].z = z;
    v[6].z = z;
    v[7].z = z;
    if (s >= 37) {
        g_bc11_0[i].flashing = 0;
    }
    if (s < 29) {
        g_bc11_0[i].flashing = 1;
    }
    if (g_bc11_0[i].flashing != 0) {
        if (++g_bc11_0[i].blinkTimer & 4) {
            v[0].col = 0xffff0000;
        } else {
            v[0].col = 0xffffffff;
        }
    } else {
        v[0].col = 0xffff0000;
    }
    v[1].col = v[0].col;
    v[2].col = v[0].col;
    v[3].col = v[0].col;
    v[4].col = 0;
    v[5].col = v[4].col;
    v[6].col = v[4].col;
    v[7].col = v[4].col;
    gfx_drawWorldPolygon(v, 8, 1);
}
#pragma pop
/* hud_hpBarCtrlTask 0x1902F0, 704 bytes */
/* desc: Per-side HPBAR task that starts the life bar's director controls for the side's team size and state. */
void hud_hpBarCtrlTask(Task *t)
{
    HudPanelWork *w = t->work;

    if (g_sides[w->side].flags0c & 0x20) {
        w->state = 0x20;
    }
    switch (w->state) {
    case 0:
        if (w->side != 0) {
            if (g_sides[w->side].b05 == 1) {
                w->ctrlId = 0x38;
            } else {
                w->ctrlId = 0x30;
            }
            director_createCtrlTask(w->ctrlId, 1, 2);
        } else {
            if (g_sides[w->side].b05 == 1) {
                w->ctrlId = 0x36;
            } else {
                w->ctrlId = 0x2B;
            }
            director_createCtrlTask(w->ctrlId, 1, 2);
        }
        w->state = 1;
    case 1:
        if (director_isCtrlDone(w->ctrlId, 2) != 0) {
            w->state = 1;
        }
        break;
    case 0x10:
        if (w->side != 0) {
            if (g_sides[w->side].b05 == 1) {
                director_createCtrlTask(0x39, 1, 2);
            } else {
                director_createCtrlTask(0x31, 1, 2);
            }
        } else {
            if (g_sides[w->side].b05 == 1) {
                director_createCtrlTask(0x37, 1, 2);
            } else {
                director_createCtrlTask(0x2C, 1, 2);
            }
        }
        w->state = 0x11;
        break;
    case 0x11:
        break;
    case 0x20:
        if (w->side != 0) {
            director_createCtrlTask(0x31, 1, 2);
            director_createCtrlTask(0x32, 1, 2);
            director_createCtrlTask(0x33, 1, 2);
            director_createCtrlTask(0x34, 1, 2);
        } else {
            director_createCtrlTask(0x2C, 1, 2);
            director_createCtrlTask(0x2D, 1, 2);
            director_createCtrlTask(0x2E, 1, 2);
            director_createCtrlTask(0x2F, 1, 2);
        }
        w->state = 0x21;
        break;
    case 0x21:
        break;
    }
}
/* hud_stockCtrlTask 0x1905B0, 1616 bytes */
void hud_stockCtrlTask(Task *arg)
{
    int a[2][2] = {{0x3a, 0x3b}, {0x42, 0x43}};
    int b[2][2] = {{0x3c, 0x3f}, {0x44, 0x47}};
    int c[2][2] = {{0x3d, 0x40}, {0x45, 0x48}};
    int d[2][5] = {{0x3e, 0x41, 0, 0, 0}, {0x46, 0x49, 0, 0, 0}};
    HudStockWork *w = arg->work;
    int side = w->side;
    int flags = 0;
    int v38, v3c;

    if (g_sides[side].b0a == 1) {
        int f = g_9bd9d8;
        if (f & 2) {
            if ((g_sides[side].b40 & 3) == 3)
                g_sides[side].i38++;
            g_sides[side].b40++;
        }
        if (f & 4)
            g_sides[side].i3c = 0xe0;
    }
    side_clampStockGauge(0, 0, side);
    side_clampStockGauge(1, 0, side);
    v38 = g_sides[side].i38 / 112;
    v3c = g_sides[side].i3c / 112;
    if (w->powerStocks != v38) {
        w->powerStocks = v38;
        flags |= 1;
    }
    w->skillStocks = v3c;
    if (w->state != 0 && w->state != 1) {
        if (flags & 1)
            w->powerState = 0x10;
        if (g_1d4d918 & 4) {
            switch (w->skillStocks) {
            case 0:
                if (w->skillState != 0 && w->skillState != 1)
                    w->skillState = 0;
                break;
            case 1:
                if (w->skillState != 0x10 && w->skillState != 0x11 && w->skillState != 0x20 && w->skillState != 0x21)
                    w->skillState = 0x20;
                break;
            case 2:
                if (w->skillState != 0x30 && w->skillState != 0x31 && w->skillState != 0x40 && w->skillState != 0x41)
                    w->skillState = 0x40;
                break;
            }
        } else {
            hud_killStockCtrls(side);
        }
    }
    switch (w->state) {
    case 0:
        w->ctrl5 = a[side][0];
        director_createCtrlTask(w->ctrl5, 1, 2);
        w->state = 1;
        break;
    case 1:
        if (director_isCtrlDone(w->ctrl5, 2))
            w->state = 16;
        break;
    case 16:
        w->ctrl5 = a[side][1];
        director_createCtrlTask(w->ctrl5, 1, 2);
        w->state = 17;
        break;
    case 17:
        break;
    }
    switch (w->powerState) {
    case 0:
        w->ctrl6 = b[side][0];
        director_createCtrlTask(w->ctrl6, 1, 2);
        w->powerState = 1;
        break;
    case 1:
        break;
    case 16:
        w->ctrl6 = b[side][1];
        director_createCtrlTask(w->ctrl6, 1, 2);
        w->powerState = 17;
        break;
    case 17:
        if (director_isCtrlDone(w->ctrl6, 2))
            w->powerState = 0;
        break;
    }
    switch (w->skillState) {
    case 0:
        hud_killStockCtrls(side);
        w->skillState = 1;
        break;
    case 1:
        break;
    case 0x10:
        hud_killStockCtrls(side);
        w->ctrl7 = c[side][0];
        director_createCtrlTask(w->ctrl7, 1, 2);
        w->skillState = 0x11;
        break;
    case 0x11:
        break;
    case 0x20:
        hud_killStockCtrls(side);
        w->ctrl7 = c[side][1];
        director_createCtrlTask(w->ctrl7, 1, 2);
        w->skillState = 0x21;
        break;
    case 0x21:
        if (director_isCtrlDone(w->ctrl7, 2))
            w->skillState = 0x10;
        break;
    case 0x30:
        hud_killStockCtrls(side);
        w->ctrl8 = d[side][0];
        director_createCtrlTask(w->ctrl8, 1, 2);
        w->skillState = 0x31;
        break;
    case 0x31:
        break;
    case 0x40:
        hud_killStockCtrls(side);
        w->ctrl8 = d[side][1];
        director_createCtrlTask(w->ctrl8, 1, 2);
        w->skillState = 0x41;
        break;
    case 0x41:
        if (director_isCtrlDone(w->ctrl8, 2))
            w->skillState = 0x30;
        break;
    }
}
/* hud_killStockCtrls 0x190C00, 128 bytes */
/* desc: Kills one side's four director controls that the side gauge task shows for its stock level. */
void hud_killStockCtrls(int a)
{
    if (a == 0) {
        director_killCtrlTask(61, 2);
        director_killCtrlTask(64, 2);
        director_killCtrlTask(62, 2);
        director_killCtrlTask(65, 2);
    } else {
        director_killCtrlTask(69, 2);
        director_killCtrlTask(72, 2);
        director_killCtrlTask(70, 2);
        director_killCtrlTask(73, 2);
    }
}
/* hud_sideGaugeBarsTask 0x190C80, 160 bytes */
/* desc: Per-side task that draws a gauge bar for each of up to three members, followed by the side's stun gauge bar. */
void hud_sideGaugeBarsTask(Task *t)
{
    int s = *(int *)t->work & 1;
    unsigned char *p;
    hud_drawMemberHealthBar(s, 0);
    p = (unsigned char *)((char *)&g_sides[0].b05 + s * 0x248);
    if (*p >= 2) {
        hud_drawMemberHealthBar(s, 1);
    }
    if (*p >= 3) {
        hud_drawMemberHealthBar(s, 2);
    }
    hud_drawStunGaugeBar(s);
}
/* hud_powerSkillGaugeBarsTask 0x190D20, 80 bytes */
/* desc: Per-side task that draws the side's power gauge bar and, when bit 4 of g_1d4d918 is set, its skill gauge bar. */
void hud_powerSkillGaugeBarsTask(Task *t)
{
    int s0 = *(int *)t->work & 1;
    hud_drawPowerGaugeBar(s0);
    if (g_1d4d918 & 4) {
        hud_drawSkillGaugeBar(s0);
    }
}
/* actor_getDamageLevel 0x190D70, 96 bytes */
/* desc: Classifies a negative damage amount into level 1, 2 or 3 (0 for none). */
int actor_getDamageLevel(int dmg)
{
    short a = dmg;
    int r = 0;
    if (a <= -1 && a >= -10) return 1;
    if (a < -10 && a >= -30) return 2;
    if (a < -30) r = 3;
    return r;
}
/* hud_getTimerTiltAmount 0x190DD0, 352 bytes */
/* desc: Returns how far a hit of the given damage level tilts the round timer: reduced for long combos and taken from a second
 * table when the attacker is the leader. */
short hud_getTimerTiltAmount(unsigned id, int v)
{
    signed char a[10] = { 0, 2, 8, 16, 32, 0, 3, 12, 24, 32 };
    signed char b[6] = { 0, 0, -1, 1, -2, 0 };
    unsigned side = (id & 0xc) >> 2;
    signed char w = v;
    unsigned t = (id & 0x30) >> 4;
    int k;

    if (w != 4) {
        k = g_sides[side].b07;
        if (k < 4) id = 0;
        else if (k < 9) id = 1;
        else if (k >= 9) id = 2;
        w = b[id * 2] + w;
        if (w < b[id * 2 + 1]) w = b[id * 2 + 1];
    }
    if (t == g_sides[side].b01)
        return a[w + 5];
    return a[w];
}
/* hud_timerTask 0x190F30, 2192 bytes */
/* desc: TIMER task that counts down the round time, starts its director controls and draws the timer sprite at an angle moved by
 * both sides' actor values. */
void hud_timerTask(Task *t)
{
 HudPanelWork *w; short x; char data[0x248]; int i; short y; short s; int d; int u36; short ww; int u48; int u12; int col; int u32v; int j; Bat190f30 batch; short hh; Hitgauge190f30 *f; int draw; short u54; char lvl; short tgt;
 u54 = 0;
    lvl = 0;
    col = 0x80FCB212;
    w = t->work;
    batch.count = 0;
    batch.ptr = data;
    if (!(g_1d4d918 & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                f = side_getMemberField10(i, j);
                if (f) {
                    d = f->h4ec;
                    if (d != 0) {
                        if (i) {
                            g_9bd9b8 = g_9bd9b8 - d;
                        } else {
                            g_9bd9b8 = g_9bd9b8 + d;
                        }
                    }
                    if (g_9bd9b8 <= -90) {
                        g_9bd9b8 = -90;
                    }
                    if (g_9bd9b8 >= 90) {
                        g_9bd9b8 = 90;
                    }
                    if (lvl < f->h4ee) {
                        lvl = f->h4ee;
                    }
                    f->h4ec = 0;
                    f->h4ee = 0;
                    if (lvl) {
                        g_9bcec8 = 0;
                        g_9bcec0 = lvl;
                    }
                }
            }
        }
    }
    if (g_9bcec8 >= 0) {
        s = g_364ca0[g_9bcec0][g_9bcec8];
        g_9bcec8++;
    } else {
        s = 0;
    }
    if (s == 100) {
        g_9bcec8 = -1;
        g_9bcec0 = 0;
        s = 0;
    }
    if (g_9bcec8 == -1 && (g_1d4d918 & 256)) {
        switch (g_9bda50) {
        case 0:
            tgt = 90;
            break;
        case 1:
            tgt = -90;
            break;
        case 2:
            if ((g_9bdb10 & 3) == 3) {
                tgt = 0;
            } else if ((g_9bdb10 & 3) == 1) {
                tgt = -90;
            } else {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
        s = tgt - g_9bd9b8;
        if (s >= 4) {
            s = 4;
        } else if (s <= -4) {
            s = -4;
        }
        g_9bd9b8 += s;
        s = 0;
    }
    w->angle = g_9bd9b8 + s;
    g_9bda60.prevSeconds = g_9bda60.seconds;
    if (g_1d4d918 & 4) {
        if (!(g_1d4d918 & ~7)) {
            if (g_9bda60.frames >= 0) {
                g_9bda60.frameCount++;
                if (!(g_9ba208 & 16)) {
                    g_9bda60.frames--;
                    if (g_9bda60.frames < 0) {
                        g_9bda60.frames = g_9bda60.framesPerSec;
                        g_9bda60.seconds--;
                    }
                    if (g_9bda60.seconds < 0) {
                        g_1d4d918 |= 0x40000;
                        g_9bda60.seconds = 0;
                    }
                }
            }
        }
    }
    g_415c60 = g_9bda60.seconds;
    if (g_9bda60.prevSeconds != g_9bda60.seconds) {
        if (g_9bda60.seconds <= 10) {
            w->state = 32;
        } else {
            w->state = 16;
        }
    }
    switch (w->state) {
    case 0:
        director_createCtrlTask(37, 1, 2);
        w->state = 1;
    case 1:
        if (director_isCtrlDone(37, 2)) {
            if (g_9bda60.seconds <= 10) {
                w->state = 32;
            } else {
                w->state = 16;
            }
        }
        break;
    case 16:
        if (g_9bda60.seconds % 10 == 9) {
            director_createCtrlTask(39, 1, 2);
        } else {
            director_createCtrlTask(41, 1, 2);
        }
        w->state = 17;
    case 17:
        break;
    case 32:
        if (g_9bda60.seconds % 10 == 9) {
            director_createCtrlTask(40, 1, 2);
        } else {
            director_createCtrlTask(42, 1, 2);
        }
        w->state = 33;
    case 33:
        break;
    }
    if (g_9bd9b8 > 0) {
        col = 0x80FF0000;
    }
    if (g_9bd9b8 < 0) {
        col = 0x800000FF;
    }
    x = g_9bc8a0[0].x;
    y = g_9bc8a0[0].y;
    hh = (g_9bc8a0[1].y - g_9bc8a0[0].y) / 2.0f;
    draw = 1;
    if (g_9bda60.seconds <= 10) {
        if (!(g_1d4d918 & 0x10100)) {
            if (w->blink & 4) {
                draw = 1;
            } else {
                draw = 0;
            }
            w->blink++;
        }
    }
    if (g_9bc8a0[0].z == 0.0f) {
        draw = 0;
    }
    if (draw) {
        if (g_settings.opt3 == 1) {
            gfx_addSpriteEntryEx(&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, (short)w->angle, 8192);
            gfx_addSpriteEntryEx(&batch, 1, x, y + hh, 0.01f, 0, 64, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, col, col, col, col, 64, 0, 0, 0, 0, (short)w->angle, 8192);
            gfx_addSpriteEntryEx(&batch, 3, x, y + hh, 0.01f, 0, 64, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1, 64, 0, 0, 0, 0, (short)w->angle, 0);
        } else {
            gfx_addSpriteEntryEx(&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, 0, 8192);
        }
    }
    w->offY += 4;
    if (w->offY >= 0) {
        w->offY = 0;
    }
    gfx_drawSpriteList(s_364290, data, batch.count, 0.0f, 0.0f, g_9bc8a0[0].z);
}
/* scene_GamePlayStartCtrlTask 0x1917C0, 256 bytes */
/* desc: Runs the opening director control, then starts the battle BGM, ends itself and opens the pause menu in game mode 8. */
void scene_GamePlayStartCtrlTask(Task *t)
{
    HudCtrlWork *w = t->work;

    switch (w->state) {
    case 0:
        director_createCtrlTask(0, 1, 2);
        w->state = 1;
    case 1:
        if (director_isCtrlDone(0, 2) == 0) {
            return;
        }
        w->state = 0x30;
    case 0x30:
        if (g_sceneId == 0x102) {
            hud_createAttractDemoCtrl();
        }
        g_1d4d918 |= 4;
        scene_GamePlayStartBgm(0);
        task_destroy(t);
        if (g_gameMode == 8) {
            g_9e95c8 = 0;
            if (g_1d11d40 == 0) {
                pause_open();
            }
        }
        break;
    }
}
/* hud_sideMessageTask 0x1918C0, 592 bytes */
/* desc: Per-side task that tests the side's event flag bits and starts the matching director controls. */
void hud_sideMessageTask(Task *t)
{
    HudCtrlWork *w = t->work;

    if (g_sides[w->side].flags0c & 0x20) hud_showSideMsgFlag20(w->side);
    if (g_sides[w->side].flags0c & 0x80) hud_showSideMsgFlag80(w->side);
    if (g_sides[w->side].flags0c & 0x100) hud_showSideMsgFlag100(w->side);
    if (g_sides[w->side].flags0c & 0x4) hud_showSideMsgFlag4(w->side);
    if (g_sides[w->side].flags0c & 0x10) hud_showSideMsgFlag10(t);
    if (g_sides[w->side].flags0c & 0x8) hud_showSideMsgFlag8(t);
    if (g_sides[w->side].flags0c & 0x1) hud_showSideMsgFlag1(t);
    if (g_sides[w->side].flags0c & 0x2) hud_showSideMsgFlag2(t);
    if (g_sides[w->side].flags0c & 0x40) hud_showSideMsgFlag40(t);
}
/* hud_showSideMsgFlag20 0x191B10, 80 bytes */
/* desc: Starts the side's director control for event flag 0x20. */
void hud_showSideMsgFlag20(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(5, 1, 2);
        break;
    case 1:
        director_createCtrlTask(6, 1, 2);
        break;
    }
}
/* hud_showSideMsgFlag80 0x191B60, 80 bytes */
/* desc: Starts the side's director control for event flag 0x80. */
void hud_showSideMsgFlag80(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(75, 1, 2);
        break;
    case 1:
        director_createCtrlTask(77, 1, 2);
        break;
    }
}
/* hud_showSideMsgFlag100 0x191BB0, 80 bytes */
/* desc: Starts the side's director control for event flag 0x100. */
void hud_showSideMsgFlag100(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(0x4C, 1, 2);
        break;
    case 1:
        director_createCtrlTask(0x4E, 1, 2);
        break;
    }
}
/* hud_showSideMsgFlag4 0x191C00, 64 bytes */
/* desc: Starts the side's director control for event flag 0x4. */
void hud_showSideMsgFlag4(int a)
{
    if (a) {
        director_createCtrlTask(4, 1, 2);
    } else {
        director_createCtrlTask(3, 1, 2);
    }
}
/* hud_showSideMsgFlag8 0x191C40, 48 bytes */
/* desc: Kills director control 8 and starts control 7 for event flag 0x8. */
void hud_showSideMsgFlag8(Task *t)
{
    director_killCtrlTask(8, 2);
    director_createCtrlTask(7, 1, 2);
}
/* hud_showSideMsgFlag10 0x191C70, 48 bytes */
/* desc: Kills director control 7 and starts control 8 for event flag 0x10. */
void hud_showSideMsgFlag10(Task *t)
{
    director_killCtrlTask(7, 2);
    director_createCtrlTask(8, 1, 2);
}
/* hud_showSideMsgFlag1 0x191CA0, 16 bytes */
/* desc: Starts director control 1 for event flag 0x1. */
void hud_showSideMsgFlag1(Task *t)
{
    director_createCtrlTask(1, 1, 2);
}
/* hud_showSideMsgFlag2 0x191CB0, 64 bytes */
/* desc: Starts director control 2 for event flag 0x2 unless the round is already ending. */
void hud_showSideMsgFlag2(Task *t)
{
    if (!(g_1d4d918 & 0x10100)) {
        director_createCtrlTask(2, 1, 2);
    }
}
/* hud_showSideMsgFlag40 0x191CF0, 16 bytes */
/* desc: Side message handler for event flag 0x40, called by hud_sideMessageTask like its sibling flag handlers. */
void hud_showSideMsgFlag40(Task *t)
{
    director_createCtrlTask(0x4A, 1, 2);
}

/* FUN_00191d00 0x191D00 */
void FUN_00191d00(Task *t)
{
    HudCtrlWork *s = t->work;
    switch (s->state) {
    case 0:
        director_createCtrlTask(14, 1, 2);
        s->state = 1;
    case 1:
        if (director_isCtrlDone(14, 2)) {
            s->state = 2;
        }
        break;
    case 2:
        ((HudCtrlWork *)task_create(hud_roundWinnerTask, "KO\0\0", 57, 3, 0)->work)->state = 0;
        g_1d4d918 |= 8;
        task_destroy(t);
        break;
    }
}
/* hud_koMessageTask 0x191DD0, 960 bytes */
/* desc: Task created with the KO name that shows the knockout message control and then creates the round winner task. */
void hud_koMessageTask(Task *t)
{
    HudCtrlWork *w = t->work;
    switch (w->state) {
    case 0:
        switch (g_9bda50) {
        case 0:
            switch (g_sides[0].b2b) {
            case 0: w->state = 0x10; break;
            case 1: w->state = 0x20; break;
            case 2: w->state = 0x30; break;
            case 3: w->state = 0x40; break;
            }
            break;
        case 1:
            switch (g_sides[1].b2b) {
            case 0: w->state = 0x10; break;
            case 1: w->state = 0x20; break;
            case 2: w->state = 0x30; break;
            case 3: w->state = 0x40; break;
            }
            break;
        case 2:
        case 3:
        default:
            w->state = 0x50;
            break;
        }
        g_92f348 |= 0x20;
        g_sides[0].h12 |= 0x800;
        g_sides[1].h12 |= 0x800;
        g_411d18 |= 1;
        slots_resetGlobals();
        break;
    case 0x10:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(9, 1, 2);
        w->ctrlId = 9;
        w->state = 0x60;
        break;
    case 0x20:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(11, 1, 2);
        w->ctrlId = 11;
        w->state = 0x60;
        break;
    case 0x30:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(12, 1, 2);
        w->ctrlId = 12;
        w->state = 0x60;
        break;
    case 0x40:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(13, 1, 2);
        w->ctrlId = 13;
        w->state = 0x60;
        break;
    case 0x50:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(10, 1, 2);
        w->ctrlId = 10;
        w->state = 0x60;
        break;
    case 0x60:
        if (director_isCtrlDone(w->ctrlId, 2)) {
            w->state = 0x70;
            g_sides[0].h12 |= 0x1000;
            g_sides[1].h12 |= 0x1000;
            g_92f348 &= 0xffdf;
            g_411d18 &= ~1;
        }
        break;
    case 0x70:
        if (g_1d4d918 & 0x20000) {
            char *q = task_create(hud_roundWinnerTask, "KO\0\0", 0x39, 3, 0)->work;
            q[1] = 0;
            g_1d4d918 |= 0x10;
            task_destroy(t);
        }
        break;
    }
}
/* hud_roundWinnerTask 0x192190, 832 bytes */
/* desc: Task that picks and plays the round result announcement for the winning side or a draw, then flags it finished and ends. */
void hud_roundWinnerTask(Task *t)
{
    HudCtrlWork *w = t->work;

    switch (w->state) {
    case 0:
        if ((unsigned)(g_gameMode - 7) < 2) {
            w->state = 0x60;
            return;
        }
        switch (g_9bda50) {
        case 0:
            if (g_sides[0].b0a == 2 && g_gameMode != 13) {
                w->state = 0x30;
            } else {
                w->state = 0x11;
                if (g_settings.playStyle == 0) {
                    if (side_sumMemberHealth(0) == 0x150) {
                        w->state = 0x10;
                    }
                } else if (g_sides[0].member[g_sides[0].b28].s08 == 0x70) {
                    w->state = 0x10;
                }
            }
            break;
        case 1:
            if (g_sides[1].b0a == 2 && g_gameMode != 13) {
                w->state = 0x30;
            } else {
                w->state = 0x21;
                if (g_settings.playStyle == 0) {
                    if (side_sumMemberHealth(1) == 0x150) {
                        w->state = 0x20;
                    }
                } else if (g_sides[1].member[g_sides[1].b28].s08 == 0x70) {
                    w->state = 0x20;
                }
            }
            break;
        case 2:
        case 3:
        default:
            w->state = 0x40;
            break;
        }
        g_1d4d918 |= 0x200;
        break;
    case 0x10:
        director_createCtrlTask(19, 1, 2);
        w->ctrlId = 19;
        w->state = 0x50;
        break;
    case 0x11:
        director_createCtrlTask(16, 1, 2);
        w->ctrlId = 16;
        w->state = 0x50;
        break;
    case 0x20:
        director_createCtrlTask(20, 1, 2);
        w->ctrlId = 20;
        w->state = 0x50;
        break;
    case 0x21:
        director_createCtrlTask(17, 1, 2);
        w->ctrlId = 17;
        w->state = 0x50;
        break;
    case 0x30:
        director_createCtrlTask(18, 1, 2);
        w->ctrlId = 18;
        w->state = 0x50;
        break;
    case 0x40:
        director_createCtrlTask(15, 1, 2);
        w->ctrlId = 15;
        w->state = 0x50;
        break;
    case 0x50:
        if (director_isCtrlDone(w->ctrlId, 2) != 0) {
            w->state = 0x60;
        }
        break;
    case 0x60:
        g_1d4d918 |= 0x20;
        task_destroy(t);
        break;
    }
}
/* hud_syncComboTaskPause 0x1924D0, 576 bytes */
/* desc: Sets or clears a halfword flag on entries 21 to 36 depending on whether entry 7 or 8 is active. */
void hud_syncComboTaskPause(HudCtrlWork *w)
{
    if (director_isCtrlActive(7, 2) != 0 || director_isCtrlActive(8, 2) != 0) {
        director_setCtrlHidden(21, 1, 2);
        director_setCtrlHidden(22, 1, 2);
        director_setCtrlHidden(23, 1, 2);
        director_setCtrlHidden(24, 1, 2);
        director_setCtrlHidden(25, 1, 2);
        director_setCtrlHidden(26, 1, 2);
        director_setCtrlHidden(27, 1, 2);
        director_setCtrlHidden(28, 1, 2);
        director_setCtrlHidden(29, 1, 2);
        director_setCtrlHidden(30, 1, 2);
        director_setCtrlHidden(31, 1, 2);
        director_setCtrlHidden(32, 1, 2);
        director_setCtrlHidden(33, 1, 2);
        director_setCtrlHidden(34, 1, 2);
        director_setCtrlHidden(35, 1, 2);
        director_setCtrlHidden(36, 1, 2);
    } else {
        director_setCtrlHidden(21, 0, 2);
        director_setCtrlHidden(22, 0, 2);
        director_setCtrlHidden(23, 0, 2);
        director_setCtrlHidden(24, 0, 2);
        director_setCtrlHidden(25, 0, 2);
        director_setCtrlHidden(26, 0, 2);
        director_setCtrlHidden(27, 0, 2);
        director_setCtrlHidden(28, 0, 2);
        director_setCtrlHidden(29, 0, 2);
        director_setCtrlHidden(30, 0, 2);
        director_setCtrlHidden(31, 0, 2);
        director_setCtrlHidden(32, 0, 2);
        director_setCtrlHidden(33, 0, 2);
        director_setCtrlHidden(34, 0, 2);
        director_setCtrlHidden(35, 0, 2);
        director_setCtrlHidden(36, 0, 2);
    }
}
/* hud_hitComboTask 0x192710, 1616 bytes */
void hud_hitComboTask(Task *t)
{
    HudCtrlWork *w;
    int side;
    Side *s;
    int flags = 0;
    int tbl[33] = {
        300, 200, 0, 600, 500, 0, 0, 0, 0, 1000, 600, 0,
        1000, 600, 0, 2000, 800, 0, 4000, 800, 0, 5000, 1000, 2,
        6000, 1500, 2, 8000, 2000, 3, 9000, 2500, 3
    };

    w = t->work;
    side = w->side;
    s = &g_sides[side];

    if (B7 == 2 && B8 == 1) {
        if (B7 > 99) B7 = 99;
        B9 = B7;
        w->state = 0;
    } else if (B7 >= 3 && B7 != B8) {
        if (B7 > 99) B7 = 99;
        B9 = B7;
        if (w->state != 0 && w->state != 1) {
            w->state = 16;
            flags = 1;
            if ((B7 / 10) % 10 != (B8 / 10) % 10) flags |= 2;
        }
    } else if (B7 == 0 && B8 >= 2) {
        B9 = B8;
        if (w->state == 0x12) w->state = 0x20;
    } else if (B7 == 0 && w->state == 0x12) {
        w->state = 0x20;
    }

    if (B7 == 0 && (int)B8 >= 0) {
        int sum = 0;
        int i;
        short a;
        for (i = 0; i < 11; i++) {
            if ((a = s->vec[i].a) != 0) {
                sum += tbl[i * 3];
                if (a >= 2) {
                    int n;
                    if (s->vec[i].c != 0) n = s->vec[i].b + tbl[i * 3 + 2] - 1;
                    else n = s->vec[i].b - 1;
                    sum += n * tbl[i * 3 + 1];
                }
            }
        }
        if (sum != 0) {
            side_addI44(side, sum);
            s->i48 = sum;
            side_clearBonusCounters(side);
        }
    }

    switch (w->state) {
    case 0:
        if (side != 0) {
            director_createCtrlTask(0x20, 1, 2);
            w->ctrlId = 0x20;
        } else {
            director_createCtrlTask(0x19, 1, 2);
            w->ctrlId = 0x19;
        }
        w->state = 1;
    case 1:
        hud_syncComboTaskPause(w);
        if (director_isCtrlDone(w->ctrlId, 2) != 0) w->state = 0x10;
        break;
    case 0x10:
        if (side != 0) {
            director_createCtrlTask(0x24, 1, 2);
            director_createCtrlTask(0x1f, 1, 2);
            if (flags & 2) director_createCtrlTask(0x22, 1, 2);
            w->ctrlId = 0x1f;
        } else {
            director_createCtrlTask(0x23, 1, 2);
            director_createCtrlTask(0x18, 1, 2);
            if (flags & 2) director_createCtrlTask(0x1b, 1, 2);
            w->ctrlId = 0x18;
        }
        w->state = 0x11;
    case 0x11:
        hud_syncComboTaskPause(w);
        if (director_isCtrlDone(w->ctrlId, 2) != 0) w->state = 0x12;
        break;
    case 0x12:
        hud_syncComboTaskPause(w);
        break;
    case 0x20:
        if (side != 0) {
            director_createCtrlTask(0x21, 1, 2);
            w->ctrlId = 0x21;
        } else {
            director_createCtrlTask(0x1a, 1, 2);
            w->ctrlId = 0x1a;
        }
        w->state = 0x21;
    case 0x21:
        hud_syncComboTaskPause(w);
        if (director_isCtrlDone(w->ctrlId, 2) != 0) w->state = 0x30;
        break;
    case 0x30:
        if (B9 >= 30) {
            if (side != 0) {
                director_createCtrlTask(0x1d, 1, 2);
                w->ctrlId = 0x1d;
            } else {
                director_createCtrlTask(0x16, 1, 2);
                w->ctrlId = 0x16;
            }
        } else if (B9 >= 20) {
            if (side != 0) {
                director_createCtrlTask(0x1c, 1, 2);
                w->ctrlId = 0x1c;
            } else {
                director_createCtrlTask(0x15, 1, 2);
                w->ctrlId = 0x15;
            }
        } else if (B9 >= 10) {
            if (side != 0) {
                director_createCtrlTask(0x1e, 1, 2);
                w->ctrlId = 0x1e;
            } else {
                director_createCtrlTask(0x17, 1, 2);
                w->ctrlId = 0x17;
            }
        }
        w->state = 0x31;
    case 0x31:
        hud_syncComboTaskPause(w);
        if (director_isCtrlDone(w->ctrlId, 2) != 0) w->state = 0x40;
        break;
    case 0x40:
        break;
    case 0x50:
        break;
    }
    B8 = B7;
}
/* hud_isVersusMode 0x192D60, 64 bytes */
/* desc: Returns 1 if the game mode is arcade versus, single play versus or team play versus. */
int hud_isVersusMode(void)
{
    if (g_gameMode != 5 && g_gameMode != 3 && g_gameMode != 1) {
        return 0;
    }
    return 1;
}
/* hud_sideInfoTask 0x192DA0, 3024 bytes */
/* desc: Per-side INFO task that draws the side's label and, when nonzero, the two-digit number in Side.h14 at the top of the
 * screen. */
void hud_sideInfoTask(Task *t)
{
    char buf[32];
    Side *p;
    int i;
    int side;
    int *w;
    int n;

    n = challenge_isFlag8000Set();
    if (n) {
        return;
    }
    w = t->work;
    side = *w;
    p = &g_sides[side];
    if (g_1d4d918 & 4) {
        if (g_gameMode == 13) {
            FUN_0020a3e0();
        } else {
            if (g_gameMode == 8) {
                return;
            }
            if (g_gameMode == 7 && side == g_9e9720) {
                if (g_9e9720 == 0) {
                    if (g_settings.playStyle == 3) {
                        if (p->h14) {
                            gfx_drawString(g_3660c0[12], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8c8, p->h14);
                            for (i = 0; i < 2; i++) {
                                gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString(g_3660c0[11], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        gfx_drawString(g_3660c0[11], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                } else {
                    if (g_settings.playStyle == 3) {
                        if (p->h14) {
                            gfx_drawString(g_3660c0[12], g_9bd538, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8c8, p->h14);
                            for (i = 0; i < 2; i++) {
                                gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString(g_3660c0[11], g_9bd538, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        gfx_drawString(g_3660c0[11], g_9bd538, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                }
            } else if (p->b0a == 1) {
                if ((g_9bdb10 & 3) == 3) {
                    if (g_gameMode != 13) {
                        switch (side) {
                        case 0:
                            if (p->h14) {
                                if (hud_isVersusMode()) {
                                    n = -1;
                                    gfx_drawString(g_3660c0[13], g_9bd538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    gfx_drawString(g_3660c0[12], g_9bd538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, p->h14);
                                for (i = 0; i < 2; i++) {
                                    gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 120, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                gfx_drawString(g_3660c0[11], g_9bd538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        case 1:
                            if (p->h14) {
                                if (hud_isVersusMode()) {
                                    n = -1;
                                    gfx_drawString(g_3660c0[13], g_9bd538, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    gfx_drawString(g_3660c0[12], g_9bd538, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, p->h14);
                                for (i = 0; i < 2; i++) {
                                    gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 552, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                gfx_drawString(g_3660c0[11], g_9bd538, 488.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        }
                    }
                } else {
                    switch (side) {
                    case 0:
                        if (g_gameMode == 6 || g_gameMode == 14) {
                            gfx_drawString(g_3660c0[12], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d0, g_9bda10);
                            for (i = 0; i < 3; i++) {
                                gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString(g_3660c0[14], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d8, p->i44);
                            for (i = 0; i < 8; i++) {
                                gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 112, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    case 1:
                        if (g_gameMode == 6 || g_gameMode == 14) {
                            gfx_drawString(g_3660c0[12], g_9bd538, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d0, g_9bda10);
                            for (i = 0; i < 3; i++) {
                                gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString(g_3660c0[14], g_9bd538, 420.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d8, p->i44);
                            for (i = 0; i < 8; i++) {
                                gfx_drawString(g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 472, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (g_settings.playStyle == 1 && g_9bc8a0[0].z > 1.0f) {
        if (side) {
            gfx_drawString(g_364c70[p->b2c], s_364290, 552.0f, 51.0f + g_9bc8a0[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        } else {
            gfx_drawString(g_364c70[p->b2c], s_364290, 62.0f, 51.0f + g_9bc8a0[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        }
    }
}
