#include "symbols.h"
#include "challenge.h"
extern char s_405580[];
extern unsigned char g_1dfbf18;
extern signed char g_3d9810[][2];
extern unsigned char (*g_3d9870[])(void);
extern unsigned char (*g_1dfbf20)(void);
/* NON-MATCHING best attempt: best 99.7%: still only ym(y-16) s4 / k(q[0]*10+i, a compiler temp n68) s3 swapped in case0-3. Parked retry 2026-12-15 tried: y-16 inline without ym (not hoisted, 95.9%), #pragma opt_propagation off (85.3%), opt_common_subs off (96.0%), k = q[0]*10; k += i (99.6%, k still a temp), inline helper cell(k,xp,y,ym) for the body (99.7%, unchanged), inline helper row(q,x,y) for the whole loop with locals i,k,ym (99.4%). k never survives as a user var, so ym (var) is always created before it; needs a way to make ym a temp created after n68, or k a real var. */
#include "perm.h"
typedef struct { int pad[4]; unsigned char *p; } S352b30;
extern UiPart g_3d9700[];
/* the challenge select screen's UI parts */
extern int g_3d9800[];
#include "settings.h"
typedef struct TaskP { char b0; char b1; char pad[0x12]; int w14; } TaskP;
extern void menu_loadGraphics(int, int);
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(signed char a, int b);
extern int menu_stepSelectionHorizontal(signed char a, int b);
extern int pad_readButtons(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void scene_MainMenuStartMode(unsigned char p);
extern void stage_playCameraAnimOnce(void);
extern void scene_MainMenu(void);
extern void menu_updateItemExit(void *a);
extern void gfx_drawUiPart(UiPart *, int, int);
extern void gfx_drawUiPartSizedZAlpha(UiPart *, int, int, int, int, int, int);
extern void gfx_drawUiPartZAlpha(UiPart *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawUiPartZ(UiPart *, int, int, int);
extern void gfx_queueUiQuadRotated(int, int, int, int, int, int, int, int, int, int, int, int, int);
extern void challenge_resultBannerTask(void);
extern void challenge_setActorClearFlags(int);
void s_352240(void);
void scene_ChallengeSelectItemTask(S352b30 *a);
void scene_ChallengeSelectCursorTask(Task *task);
void scene_ChallengeSelectDrawHeader(int a, int b);
void scene_ChallengeSelectDetailTask(Task *task);
void pause_challengeDetailTask(Task *task);
void challenge_updateFight(void);
void challenge_resetState(void);
void challenge_resetForRestart(void);
void challenge_resetForRetry(void);

/* FUN_00352240 0x352240, 2288 bytes */
void s_352240(void)
{
    short s0, s1;
    short i;
    unsigned char *p;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_challenge.b00;
        g_1dde800 = g_1dde808 % 10;
        g_1dde7f8 = g_1dde808 / 10;
        g_1dde818++;
        g_1dfbf18 = 0;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 6) {
            switch (g_1dde7c8) {
            case 0:
            case 2:
                menu_createItemTask(scene_ChallengeSelectItemTask, 0, g_1dde7c8, -640, g_1dde7c8 * 64 + 128, 80);
                g_1dde7c8++;
                break;
            case 1:
                menu_createItemTask(scene_ChallengeSelectItemTask, 1, g_1dde7c8, 640, g_1dde7c8 * 64 + 128, 96);
                g_1dde7c8++;
                break;
            case 3:
                menu_createLastItemTask(scene_ChallengeSelectItemTask, 1, g_1dde7c8, 640, g_1dde7c8 * 64 + 128, 96);
                g_1dde7c8++;
                break;
            case 4:
                menu_createItemTask(scene_ChallengeSelectItemTask, 0, 4, -288, 400, 96);
                g_1dde7c8++;
            case 5:
                menu_createItemTask(scene_ChallengeSelectItemTask, 1, 5, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        g_1dde7d0++;
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            challenge_resetUiState();
            task_create(scene_ChallengeSelectCursorTask, s_405580, 0, 0, 0);
        }
        break;
    case 2:
        s0 = pad_readButtons(2, 0, 0);
        s1 = g_1dde800;
        if (g_1dde7f8 < 4)
            g_1dde800 = (signed char)menu_stepSelectionHorizontal(g_1dde800, 10);
        if (s1 == g_1dde800)
            g_1dde7f8 = (signed char)menu_stepSelectionVertical(g_1dde7f8, 5);
        g_1dde808 = g_1dde800 + g_1dde7f8 * 10;
        if (((s0 & 0x2000) && g_1dde808 >= 40) || (s0 & 0x4000)) {
            if (s0 & 0x2000)
                FUN_0014e3f0(294, 0);
            else
                FUN_0014e3f0(318, 0);
            g_1dde818 = 9;
            g_1dde810 = 0;
        } else if (s0 & 0x2000) {
            FUN_0014e3f0(294, 0);
            menu_loadGraphics(g_1dde808, 10);
            task_create(scene_ChallengeSelectDetailTask, s_405580, 0, 0, 0);
            g_1dfbf28 = 0.95f;
            g_1dde818 = 3;
        }
        break;
    case 3:
        s0 = pad_readButtons(2, 0, 0);
        if (s0 & 0x2000) {
            FUN_0014e3f0(294, 0);
            g_9e9720 = (pad_readButtons(0, 0, 0x2000) != 0) ^ 1;
            task_create(menu_closeBarsTask, s_405580, 0, 0, 0);
            g_1dde7e0 = 0;
            g_1dde810 = 0;
            g_1dde818 = 4;
        } else if (s0 & 0x4000) {
            FUN_0014e3f0(318, 0);
            g_1dde818 = 2;
        } else if (s0 & 0x200) {
            FUN_0014e3f0(294, 0);
            g_1dde818 = 5;
            if (++g_1dde808 >= 40)
                g_1dde808 = 0;
        } else if (s0 & 0x100) {
            FUN_0014e3f0(294, 0);
            g_1dde818 = 5;
            if (--g_1dde808 < 0)
                g_1dde808 = 39;
        }
        break;
    case 4:
        if (g_1dde810 & 8) {
            challenge_resetState();
            g_challenge.b00 = g_1dde808;
            g_settings.arcadeMode = 1;
            g_settings.opt3 = 0;
            g_challenge.h3a = 99;
            g_challenge.b45 = 5;
            g_challenge.b46 = 5;
            g_1dde808 = 2;
            g_settings.playStyle = g_3d9810[g_challenge.b00][1];
            g_challenge.b2c = g_3d9810[g_challenge.b00][0];
            if (g_challenge.b2c == 253) {
                p = g_1dde830;
                for (i = 0; i < 48; i++) {
                    if (i >= 33 && i <= 37)
                        *p = 0;
                    else
                        *p = 255;
                    p++;
                }
                for (i = 0; i < 3; i++)
                    g_challenge.b2d[i] = menu_pickRandomPoolChara();
                g_challenge.b2c = 0;
            }
            if (g_challenge.b2c == 252) {
                g_challenge.b2d[0] = 0;
                g_challenge.b2d[1] = 4;
                g_challenge.b2d[2] = 2;
                g_challenge.b2c = 0;
            }
            if (g_challenge.b2c == 241) {
                g_challenge.b2d[0] = 30;
                g_challenge.b2d[1] = 31;
                g_challenge.b2d[2] = 32;
                g_challenge.b2c = 0;
            }
            g_1dde808 = 0;
            g_challenge.b30 = 3;
            if (g_settings.playStyle == 1) {
                g_1dde808 = 2;
                g_challenge.b30 = 1;
            }
            g_challenge.perSide[0] = 112;
            g_challenge.perSide[1] = 112;
            g_challenge.h40 = 112;
            g_challenge.h42 = 112;
            g_1d4d918 = 0;
            g_1dfbf20 = g_3d9870[g_challenge.b00];
            g_1dfbf20();
            scene_MainMenuStartMode(g_9e9720);
            challenge_resetUiState();
            g_1dde818 = 10;
        }
        break;
    case 5:
        g_1dde800 = g_1dde808 % 10;
        g_1dde7f8 = g_1dde808 / 10;
        menu_loadGraphics(g_1dde808, 10);
        task_create(scene_ChallengeSelectDetailTask, s_405580, 0, 0, 0);
        g_1dfbf28 = 0.95f;
        g_1dde818 = 3;
        break;
    case 9:
        g_1dde7d0++;
        if (g_1dde7d0 > 30) {
            scene_setCurrent((int)scene_MainMenu);
            g_1dde820 = 0;
            g_1dde818 = 9;
            g_1dde800 = 4;
            g_1dde7f8 = 0;
            g_gameMode = 0;
            stage_playCameraAnimOnce();
            scene_setCurrent((unsigned int)scene_MainMenu);
        }
        break;
    }
}
/* scene_ChallengeSelectItemTask 0x352B30, 656 bytes */
/* desc: Task that draws one item of the challenge select screen: a row of ten numbered challenge cells or one of the two bottom
 * items. */
void scene_ChallengeSelectItemTask(S352b30 *a)
{
    signed char *q;
    int y, x, i, k, ym;
    if (g_1dde818 == 10) {
        task_destroy(a);
        return;
    }
    menu_updateItemExit(a);
    q = (signed char *)a->p;
    x = *(short *)(q + 2);
    y = *(short *)(q + 4);
    switch (q[0]) {
    case 0: case 1: case 2: case 3:
        /* PERM region: ym (y-16) s4 / k temp s3 swapped (target the reverse) */
        PERM_RANDOMIZE(
        i = 0;
        ym = y - 16;
        for (; i < 10; i++) {
            k = q[0] * 10 + i;
            gfx_drawUiPart(&g_3d9700[g_3d9800[g_9bec50[k]]], x + i * 48, y);
            gfx_queueUiQuad(x + i * 48, ym, -22477, 32, 32, (k % 8) * 32, (k / 8) * 32 + 192, 32, 32, 255, 0, 1);
        }
        )
        break;
    case 4:
        if (g_1dde818 == 3) {
            for (i = 0; i < 4; i++) {
                gfx_drawUiPart(&g_3d9700[i + 17], x + i * 64, y);
            }
        } else {
            for (i = 2; i < 4; i++) {
                gfx_drawUiPart(&g_3d9700[i + 17], x + i * 64, y);
            }
        }
        break;
    case 5:
        gfx_drawUiPart(&g_3d9700[10], x, y);
        gfx_drawUiPartZAlpha(g_3d9700, x, y, -22488, 160);
        gfx_drawUiPartSizedZAlpha(&g_3d9700[1], x + 32, y, -22488, 64, 32, 160);
        gfx_drawUiPartZAlpha(&g_3d9700[2], x + 96, y, -22488, 160);
        break;
    }
}
/* scene_ChallengeSelectCursorTask 0x352DC0, 288 bytes */
/* desc: task that draws the challenge grid cursor, or the extra entry past number 40 */
void scene_ChallengeSelectCursorTask(Task *task)
{
    int x, y, z;
    if (4 < g_1dde818 && g_1dde818 != 5) {
        task_destroy(task);
        return;
    }
    if (g_1dde808 >= 40) {
        gfx_drawUiPartZ(&g_3d9700[3], 480, 400, -22487);
        gfx_drawUiPartSizedZAlpha(&g_3d9700[4], 512, 400, -22487, 64, 32, 255);
        gfx_drawUiPartZ(&g_3d9700[5], 576, 400, -22487);
    } else {
        x = (g_1dde808 % 10) * 48 + 64;
        y = g_1dde808 / 10;
        z = y * 64 + 112;
        if (y == 1 || y == 3)
            x += 16;
        gfx_drawUiPart(&g_3d9700[9], x, z);
    }
}
/* fun_00352ee0 0x352EE0, 96 bytes */
/* desc: Draws the two-part challenge mode title in the menu header. */
void scene_ChallengeSelectDrawHeader(int a, int b)
{
    gfx_drawUiPartZ(&g_3d9700[11], a, b, -22457);
    gfx_drawUiPartZ(&g_3d9700[12], a + 256, b, -22457);
}
/* scene_ChallengeSelectDetailTask 0x352F40, 432 bytes */
/* desc: task that zooms in the selected challenge's detail panel while it is being confirmed */
void scene_ChallengeSelectDetailTask(Task *task)
{
  float t;
  int w;
  int h;
  int y;
  int y2;
  int x;
  if (!((g_1dde818 > 2) && (g_1dde818 <= (5 - 1))))
  {
    task_destroy(task);
    return;
  }
  if (g_1dfbf28 >= 0.05f)
  {
    g_1dfbf28 = g_1dfbf28 - 0.05f;
  }
  else
  {
    g_1dde810 = 2;
    g_1dfbf28 = 0.0f;
  }
  t = 1.0f - g_1dfbf28;
  h = 192.0f * t;
  w = 512.0f * t;
  y = 240 - (w / 2);
  y2 = y - 16;
  x = 320 - (h / 2);
  gfx_queueUiQuadRotated(x, y2, -22477, h, w, 32, 0, 192, 512, 208, 0, 2, 90);
  gfx_queueUiQuadRotated(x, y2, -22477, h, w, 32, 0, 192, 512, 255, 0, 3, 90);
}
static inline int center(int c, int s)
{
    return c - s / 2;
}

/* pause_challengeDetailTask 0x3530F0, 432 bytes */
/* desc: task created from the challenge pause menu that zooms in the current challenge's detail panel */
void pause_challengeDetailTask(Task *task)
{
    int h, w, y, x;
    if (g_1dde818 != 1 || g_9e9738 == 0) {
        task_destroy(task);
        return;
    }
    if (g_1dfbf28 >= 0.05f) {
        g_1dfbf28 = g_1dfbf28 - 0.05f;
    } else {
        g_1dde810 = 2;
        g_1dfbf28 = 0;
    }
    w = 192.0f * (1.0f - g_1dfbf28);
    h = 512.0f * (1.0f - g_1dfbf28);
    y = center(240, h) - 16;
    x = center(320, w);
    gfx_queueUiQuadRotated(x, y, -22477, w, h, 32, 0, 192, 512, 208, 0, 0, 90);
    gfx_queueUiQuadRotated(x, y, -22477, w, h, 32, 0, 192, 512, 255, 0, 1, 90);
}
/* challenge_updateFight 0x3532A0, 464 bytes */
/* desc: per-frame challenge mode fight update that runs the current challenge's check and handles clearing it */
void challenge_updateFight(void)
{
    unsigned char r;
    if (g_gameMode == 7 && g_9bd9d0 != 0xFF && (g_1d4d918 & 4)) {
        switch (g_challenge.b01) {
        case 0:
            g_settings.arcadeMode = 1;
            g_settings.opt3 = 0;
            g_challenge.b34 = g_sides[0].b28;
            g_challenge.b37 = g_sides[1].b28;
            g_challenge.b35 = g_sides[0].b29;
            g_challenge.b38 = g_sides[1].b29;
            g_challenge.b36 = g_sides[0].b2a;
            g_challenge.b39 = g_sides[1].b2a;
            g_challenge.b01 = g_challenge.b01 + 1;
            return;
        case 1:
            g_settings.arcadeMode = 1;
            g_1dfbf20 = g_3d9870[g_challenge.b00];
            r = g_1dfbf20();
            g_challenge.b0b = r;
            if (r) {
                void *q = task_create(challenge_resultBannerTask, s_405580, 0, 0x34, 0)->work;
                ((TaskP *)q)->b1 = 0;
                ((TaskP *)q)->w14 = 0;
                g_1dfbf28 = 2.0f;
                g_1dde7e0 = 0;
                g_1dde7e8 = 0;
                if (g_challenge.b0b == 1)
                    g_9bec50[g_challenge.b00] = 1;
                g_challenge.b01 = g_challenge.b01 + 1;
                return;
            }
            break;
        case 2:
            challenge_setActorClearFlags(2);
            break;
        }
    }
}
/* challenge_resetState 0x353470, 144 bytes */
/* desc: clears the whole challenge progress state including the phase byte */
void challenge_resetState(void)
{
    g_challenge.b01 = 0;
    g_challenge.step = 0;
    g_challenge.b0b = 0;
    g_challenge.b08 = 0;
    g_challenge.b09 = 0;
    g_challenge.w04 = 0;
    g_challenge.b0a = 0;
    g_challenge.w0c = 0;
    g_challenge.w10 = 0;
    g_challenge.flags = 0;
    g_challenge.w18 = 0;
    g_challenge.w1c = 0;
    g_challenge.w20 = 0;
    g_challenge.w24 = 0;
    g_challenge.w28 = 0;
    g_challenge.h32 = 0;
    g_challenge.b44 = 0;
}
#pragma opt_unroll_loops off
/* challenge_resetForRestart 0x353500, 416 bytes */
/* desc: resets challenge and side state for a restart from the pause menu, keeping the b45 and b46 counters */
void challenge_resetForRestart(void)
{
    Side *s;
    int i;
    signed char c1, c2;

    g_challenge.step = 0;
    g_challenge.b08 = 0;
    g_challenge.b09 = 0;
    g_challenge.w04 = 0;
    g_challenge.b0a = 0;
    g_challenge.w0c = 0;
    g_challenge.w10 = 0;
    g_challenge.flags = 0;
    g_challenge.w18 = 0;
    g_challenge.w1c = 0;
    g_challenge.w20 = 0;
    g_challenge.w24 = 0;
    g_challenge.w28 = 0;
    g_challenge.h32 = 0;
    g_challenge.b0b = 0;
    g_challenge.b44 = 0;
    g_sides[0].b28 = g_challenge.b34;
    g_sides[1].b28 = g_challenge.b37;
    g_sides[0].b29 = g_challenge.b35;
    g_sides[1].b29 = g_challenge.b38;
    g_sides[0].b2a = g_challenge.b36;
    g_sides[1].b2a = g_challenge.b39;
    i = 0;
    s = &g_sides[0];
    do {
        s->h14 = 0;
        s->b06 = 0xFF;
        s->b07 = 0;
        s->b08 = 0;
        s->b09 = 0;
        s->h1c = 0;
        s->h1e = 0;
        s->h20 = 0;
        s->h22 = 0;
        s->h24 = 0;
        s->h26 = 0;
        i++;
        s++;
    } while (i < 2);
    c1 = (*(signed char *)&g_challenge.b45);
    c2 = (*(signed char *)&g_challenge.b46);
    g_1dfbf20 = g_3d9870[g_challenge.b00];
    g_1dfbf20();
    (*(signed char *)&g_challenge.b45) = c1;
    (*(signed char *)&g_challenge.b46) = c2;
    challenge_resetUiState();
}
#pragma opt_unroll_loops off
/* challenge_resetForRetry 0x3536A0, 496 bytes */
/* desc: resets challenge and side state for a retry from the retry prompt and decrements one of the b45/b46 counters */
void challenge_resetForRetry(void)
{
    Side *s;
    int i;
    signed char c1, c2;

    g_challenge.b01 = 0;
    g_challenge.step = 0;
    g_challenge.b08 = 0;
    g_challenge.b09 = 0;
    g_challenge.w04 = 0;
    g_challenge.b0a = 0;
    g_challenge.w0c = 0;
    g_challenge.w10 = 0;
    g_challenge.flags = 0;
    g_challenge.w18 = 0;
    g_challenge.w1c = 0;
    g_challenge.w20 = 0;
    g_challenge.w24 = 0;
    g_challenge.w28 = 0;
    g_challenge.h32 = 0;
    g_challenge.b0b = 0;
    g_challenge.b44 = 0;
    g_sides[0].b28 = g_challenge.b34;
    g_sides[1].b28 = g_challenge.b37;
    g_sides[0].b29 = g_challenge.b35;
    g_sides[1].b29 = g_challenge.b38;
    g_sides[0].b2a = g_challenge.b36;
    g_sides[1].b2a = g_challenge.b39;
    i = 0;
    s = &g_sides[0];
    do {
        s->h14 = 0;
        s->b06 = 0xFF;
        s->b07 = 0;
        s->b08 = 0;
        s->b09 = 0;
        s->h1c = 0;
        s->h1e = 0;
        s->h20 = 0;
        s->h22 = 0;
        s->h24 = 0;
        s->h26 = 0;
        i++;
        s++;
    } while (i < 2);
    c1 = (*(signed char *)&g_challenge.b45);
    c2 = (*(signed char *)&g_challenge.b46);
    g_1dfbf20 = g_3d9870[g_challenge.b00];
    g_1dfbf20();
    if (c2 >= c1) {
        if (c2 > 0)
            c2--;
    } else if (c1 > 0)
        c1--;
    (*(signed char *)&g_challenge.b45) = c1;
    (*(signed char *)&g_challenge.b46) = c2;
    challenge_resetUiState();
}
