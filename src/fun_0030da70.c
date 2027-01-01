/* scene_GamePlayFightSetup 0x30DA70, 3664 bytes: battle scene init (scene fn, called through scene_change)
 * Matched 2026-12-15: in the task loop `s = &g_sides[i]` comes after the id/base computation, so the s IV is
 * initialised after the i and i<<2 IVs in the preheader (lui s5; move s2; move s7; addiu s5). Fixed 2026-12-11: g_415c58/50 block regs by
 * indexing g_3c0730[g_415c58] (stored value forwarded, no o local); `or s0` operands via id = (i<<2)&0xc;
 * base = (i&3) | id (separate dst; base |= / single expr / base = base|x all gave the wrong order). */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_nextObjDepth FUN_0012f9c0_shared_h
#define actor_updateListedFacing FUN_0014a930_shared_h
#define stage_createTasks FUN_00150cc0_shared_h
#define gfx_clearSpriteGroupQueue FUN_00152290_shared_h
#define actor_applyMirrorOffsets FUN_00161570_shared_h
#define actor_updateStageHalfFlags FUN_001618e0_shared_h
#define obj_applyWorldShiftWithCam FUN_00161ab0_shared_h
#define obj_applyWorldShiftAndClear FUN_00161bb0_shared_h
#define aft_createCtrlTask FUN_00161ed0_shared_h
#define gfx_createSlideBoxPair FUN_0016a8b0_shared_h
#define actor_resetDrawQueue FUN_001738a0_shared_h
#define side_initDirectorWork FUN_0017d790_shared_h
#define FUN_0017dba0 FUN_0017dba0_shared_h
#define actor_clearLinkedPairs FUN_0017e850_shared_h
#define actor_updateLinkedPairs FUN_0017ec90_shared_h
#define actor_updateGuardInputs FUN_00183c40_shared_h
#define com_updateMemberControl FUN_00184cc0_shared_h
#define side_ageH12Flags FUN_00184da0_shared_h
#define actor_updatePartner FUN_001860f0_shared_h
#define actor_initGaugeParams FUN_00189aa0_shared_h
#define side_updateTeamId FUN_0018b7c0_shared_h
#define actor_getCharBattleTable11Value FUN_0018e2e0_shared_h
#define actor_runCollisionPass FUN_001940f0_shared_h
#define director_resetSlots FUN_00322b60_shared_h
#define director_setBattleDepthRamp FUN_003231a0_shared_h
#define practice_applySideControl FUN_0033a790_shared_h
#define practice_resetMemberHealth FUN_0033a950_shared_h
#define cam_resetScroll cam_resetScroll_shared_h
#define practice_applyGaugeMode practice_applyGaugeMode_shared_h
#define task_create task_create_shared_h
#include "symbols.h"
#undef gfx_nextObjDepth
#undef actor_updateListedFacing
#undef stage_createTasks
#undef gfx_clearSpriteGroupQueue
#undef actor_applyMirrorOffsets
#undef actor_updateStageHalfFlags
#undef obj_applyWorldShiftWithCam
#undef obj_applyWorldShiftAndClear
#undef aft_createCtrlTask
#undef gfx_createSlideBoxPair
#undef actor_resetDrawQueue
#undef side_initDirectorWork
#undef FUN_0017dba0
#undef actor_clearLinkedPairs
#undef actor_updateLinkedPairs
#undef actor_updateGuardInputs
#undef com_updateMemberControl
#undef side_ageH12Flags
#undef actor_updatePartner
#undef actor_initGaugeParams
#undef side_updateTeamId
#undef actor_getCharBattleTable11Value
#undef actor_runCollisionPass
#undef director_resetSlots
#undef director_setBattleDepthRamp
#undef practice_applySideControl
#undef practice_resetMemberHealth
#undef cam_resetScroll
#undef practice_applyGaugeMode
#undef task_create
#include "scene.h"
#include "challenge.h"
#include "settings.h"
#include "practice.h"

typedef struct TaskRec { char pad[0x10]; void *p; } TaskRec;

typedef struct ActorI {
    char           pad000[4];
    float          f04;        /* 0x004 */
    unsigned char  b08;        /* 0x008 */
    char           pad009[0x8c - 0x9];
    unsigned char  b8c;        /* 0x08C */
    char           pad08d[0x90 - 0x8d];
    float          f90;        /* 0x090 */
    float          f94;        /* 0x094 */
    char           pad098[0x9c - 0x98];
    char           a9c[0xdc - 0x9c];
    unsigned int   id;         /* 0x0DC */
    char           pad0e0[0xea - 0xe0];
    unsigned short hea;        /* 0x0EA */
    unsigned short hec;        /* 0x0EC */
    char           pad0ee[0x48c - 0xee];
    unsigned int   state;      /* 0x48C */
    unsigned int   flags490;   /* 0x490 */
    unsigned int   flags494;   /* 0x494 */
    unsigned int   flags498;   /* 0x498 */
    unsigned int   flags49c;   /* 0x49C */
    char           pad4a0[0x4a4 - 0x4a0];
    unsigned char  b4a4;       /* 0x4A4 */
} ActorI;

extern int g_1dc0398;
extern unsigned char g_9bda50;
extern int g_9ba1f8;
extern unsigned char g_9bda90[];
extern unsigned char g_9bb830[];
extern unsigned char g_415c58, g_415c50;
extern signed char g_9bda08, g_9bd9f8;
extern signed char g_3c0770[][2];
extern signed char g_3c0730[][8];
extern short g_3c0790[];
extern short g_9bd9b8;
extern unsigned char g_9bcec0;
extern unsigned char g_9bd9d8;
extern unsigned char g_9bdad8;
extern char s_403628[], s_403630[], s_3636e8[];

extern void stage_createTasks(void);
extern void cam_resetScroll(void);
extern void actor_resetDrawQueue(void);
extern void gfx_clearSpriteGroupQueue(void);
extern void actor_clearLinkedPairs(void);
extern void FUN_0017dba0(void);
extern void gfx_initSolidPalettes(void);
extern void director_resetSlots(void);
extern void fillFloatRamp(int c, int d, float a, float b);
extern void director_setBattleDepthRamp(int c, int d, float a, float b);
extern TaskRec *task_create(void *fn, char *name, int a, int b, int c);
extern void actor_updateLinkedPairs(void), actor_applyMirrorOffsets(void), obj_applyWorldShiftWithCam(void), cam_updateScrollTask(void);
extern void FUN_00161680(void), actor_updateStageHalfFlags(void), actor_resolveContactLinksTask(void), actor_updateListedFacing(void);
extern void obj_applyWorldShiftAndClear(void), actor_runCollisionPass(void), actor_updateGuardInputs(void);
extern void com_updateMemberControl(void), side_ageH12Flags(void), actor_updatePartner(void), FUN_00141cf0(void);
extern void gfx_createSlideBoxPair(unsigned char, int);
extern int  versus_clampedDiff(int a);
extern void gfx_initDepthRanks(void);
extern int  aft_createCtrlTask(TaskRec *t, int id);
extern void side_initDirectorWork(void *p, int side);
extern void actor_initCommonWork(int id, int c, ActorI *a);
extern void actor_setPosition(ActorI *a, short b, int c);
extern float gfx_nextObjDepth(unsigned a, unsigned char b);
extern short actor_getCharBattleTable11Value(unsigned short a);
extern void actor_initGaugeParams(int id, int c, ActorI *a, unsigned char side, unsigned char m);
extern void *charRes_get(int);
extern void gfx_initSpriteWorkWithData(void *, void *, void *);
extern void actor_createStartPartners(TaskRec *t);
extern void side_updateTeamId(int side);
extern void practice_applySideControl(void);
extern void practice_applyGaugeMode(void);
extern void practice_resetMemberHealth(void);
extern void scene_GamePlayFightStartLoop(int);

/* desc: Gameplay state run once after loading that resets the round state, sets the round time and difficulty and creates the
 * fight tasks and both sides' actors. */
void scene_GamePlayFightSetup(int arg)
{
    unsigned char o;
    Side *s;
    int i, j;
    int sel;
    int n, r;
    int base, id;
    TaskRec *t;
    ActorI *a;
    int c;
    Side *p;
    int k, m;

    g_1dc0398 = 0;
    sel = 0;
    task_initPool();
    slots_releaseAll();
    g_9bda00 = 0;
    stage_createTasks();
    cam_resetScroll();
    g_9bda50 = 3;
    g_9bda60.seconds = 99;
    g_9bda60.prevSeconds = 0;
    g_9bda60.frameCount = 0;
    if (g_gameMode == 8)
        g_1dde8d0 = 0;

    if (g_settings.arcadeMode == 1) {
        switch (g_gameOpts.o2) {
        case 0: g_9bda60.framesPerSec = 126; g_9bda60.frames = 126; break;
        case 1: g_9bda60.framesPerSec = 108; g_9bda60.frames = 108; break;
        default:
        case 2: g_9bda60.framesPerSec = 90; g_9bda60.frames = 90; break;
        case 3: g_9bda60.framesPerSec = 72; g_9bda60.frames = 72; break;
        case 4: g_9bda60.framesPerSec = 54; g_9bda60.frames = 54; break;
        case 5: g_9bda60.framesPerSec = -1; g_9bda60.frames = -1; break;
        }
    } else {
        switch (g_gameOpts.o2) {
        case 0: g_9bda60.framesPerSec = 134; g_9bda60.frames = 134; break;
        case 1: g_9bda60.framesPerSec = 126; g_9bda60.frames = 126; break;
        default:
        case 2: g_9bda60.framesPerSec = 108; g_9bda60.frames = 108; break;
        case 3: g_9bda60.framesPerSec = 90; g_9bda60.frames = 90; break;
        case 4: g_9bda60.framesPerSec = 72; g_9bda60.frames = 72; break;
        case 5: g_9bda60.framesPerSec = -1; g_9bda60.frames = -1; break;
        }
    }

    switch (g_gameMode) {
    case 8:
    case 14:
    case 6:
        g_9bda60.framesPerSec = -1; g_9bda60.frames = -1;
        break;
    case 7:
        if (g_challenge.h3a == -1) {
            g_9bda60.seconds = 99;
            g_9bda60.framesPerSec = -1; g_9bda60.frames = -1;
        } else {
            g_9bda60.seconds = g_challenge.h3a;
            g_9bda60.framesPerSec = 90; g_9bda60.frames = 90;
        }
        break;
    case 13:
        if (g_settings.arcadeMode == 1) {
            g_9bda60.framesPerSec = 90; g_9bda60.frames = 90;
        } else {
            g_9bda60.framesPerSec = 108; g_9bda60.frames = 108;
        }
        break;
    }

    if (g_settings.opt3 == 0 && g_gameMode != 7 && g_sides[0].b05 != g_sides[1].b05) {
        g_9bda60.framesPerSec = -1; g_9bda60.frames = -1;
    }
    if (g_sceneId == 0x102) {
        g_9bda60.framesPerSec = 90; g_9bda60.frames = 90;
    }
    actor_resetDrawQueue();
    gfx_clearSpriteGroupQueue();
    actor_clearLinkedPairs();
    FUN_0017dba0();
    fx_resetScreenDimState_2();
    g_9ba1f8 = 0;
    gfx_initSolidPalettes();

    for (i = 0; i < 4; i++) {
        s = &g_sides[i];
        s->b50 &= ~8;
        s->b06 = 0x55;
        s->b2c = 0;
        s->b07 = 0;
        s->b08 = 0;
        s->flags0c = 0;
        s->h12 = 0;
        s->b03 = s->b28;
        s->w64[0] = 0;
        s->w64[1] = 0;
        s->i48 = 0;
        s->i54 = 0;
        s->i58 = 0;
        s->i5c = 0;
        s->i60 = 0;
        if (g_9bdb00 & (1 << i))
            s->i4c += g_9bda90[i];
        s->i44 = s->i4c;
        for (j = 0; j < 3; j++) {
            (&s->w64[2])[j] = 0;
            s->memberPtr[j] = 0;
            s->objTbl[j] = 0;
            s->member[j].m18 = 0;
            s->member[j].m19 = 0;
        }
        for (j = 0; j < 6; j++) {
            s->w90[j] = 0;
            s->wa8[j] = 0;
        }
        for (j = 0; j < 16; j++) {
            s->wc0[j] = 0;
            s->w100[j] = 0;
        }
        if (s->b0a == 1)
            sel = i;
    }
    g_9bdb00 = 0;
    g_1d4d918 = 0;
    g_9bb830[0] = 0;
    g_9bb831 = 0;
    director_resetSlots();
    fillFloatRamp(1, 5, 3.0f, 0.01f);
    director_setBattleDepthRamp(6, 100, 15.0f, 0.01f);
    fillFloatRamp(256, 300, 2.6f, 0.0001f);

    if (g_gameMode == 6 || g_gameMode == 14) {
        g_415c60 = 0;
        g_415c58 = 0;
        g_415c50 = 0;
    } else if (g_gameMode == 7) {
        g_415c60 = 0;
        g_415c58 = g_challenge.b45;
        g_415c50 = g_challenge.b46;
    } else {
        g_415c60 = 0;
        g_415c58 = g_gameOpts.o1;
        if (g_sceneId == 0x102) {
            g_415c58 = 3;
            g_415c50 = 3;
        } else {
            n = g_9bda90[sel] * g_3c0770[g_9bda08][0];
            if (n <= g_3c0770[g_9bda08][1])
                n = g_3c0770[g_9bda08][1];
            g_415c68 = n;
            r = n + g_3c0730[g_415c58][g_9bd9f8];
            if (r < 0)
                r = 0;
            if (r > 7)
                r = 7;
            g_415c50 = r;
        }
    }

    g_9bd9b8 = 0;
    g_9bcec0 = 0;
    g_9b4510 = 0;
    g_9b4508 = 0;
    task_create(actor_updateLinkedPairs, s_403628, 36, 0, 0);
    task_create(actor_applyMirrorOffsets, s_403628, 36, 0, 0);
    task_create(obj_applyWorldShiftWithCam, s_403628, 36, 0, 0);
    task_create(cam_updateScrollTask, s_403628, 36, 0, 0);
    task_create(FUN_00161680, s_403628, 36, 0, 0);
    task_create(actor_updateStageHalfFlags, s_403628, 36, 0, 0);
    task_create(actor_resolveContactLinksTask, s_403628, 36, 0, 0);
    task_create(actor_updateListedFacing, s_403628, 38, 0, 0);
    task_create(obj_applyWorldShiftAndClear, s_403628, 56, 0, 0);
    task_create(actor_runCollisionPass, s_403628, 56, 0, 0);
    task_create(actor_updateGuardInputs, s_403628, 18, 0, 0);
    gfx_createSlideBoxPair(1, arg);

    for (i = 0; i < 4; i++) {
        s = &g_sides[i];
        s->i38 = 0;
        s->i3c = 0;
        for (j = 0; j < 3; j++) {
            if (s->b0a == 2) {
                if (g_9bd9d8 & 1)
                    s->member[j].s08 = g_3c0790[g_9bd9f8];
                else
                    s->member[j].s08 = 112;
            } else {
                s->member[j].s08 = 112;
            }
            if (g_gameMode == 13 && versus_clampedDiff(i) > 0)
                s->member[j].s08 = 56;
            if (g_gameMode == 7)
                s->member[j].s08 = *(short *)&g_challenge.perSide[i];
            s->member[j].s0a = s->member[j].s08;
            s->member[j].stunGauge = 112;
            s->member[j].guardGauge = 112;
        }
    }
    gfx_initDepthRanks();

    for (i = 0; i < 2; i++) {
        t = task_create(com_updateMemberControl, s_403628, i + 2, 2, 0);
        *(short *)t->p = i;
        t = task_create(side_ageH12Flags, s_403630, i + 6, 1, 0);
        id = (i << 2) & 0xc;
        base = (i & 3) | id;
        s = &g_sides[i];
        *(unsigned char *)t->p = base | 0x100;
        s->w64[1] = (int)task_create((void *)g_363c40[0], s_403628, i + 10, 36, 0);
        for (j = 0; j < s->b05; j++) {
            if (g_gameMode == 13)
                id = ((j << 4) & 0x30) | base | 0x100;
            else if (s->b0a == 1)
                id = ((j << 4) & 0x30) | base | 0x100;
            else
                id = ((j << 4) & 0x30) | base | 0x200;
            (&s->w64[2])[j] = (int)task_create(actor_updatePartner, s_403628, i + 14, 0x60c, 0);
            s->memberPtr[j] = (int *)task_create(FUN_00141cf0, s_403628, i + 19, 0x60c, 0);
            s->objTbl[j] = (int *)aft_createCtrlTask((TaskRec *)s->memberPtr[j], id);
        }
        s->w64[0] = (int)s->memberPtr[s->b03];
    }

    for (k = 0; k < 2; k++) {
        p = &g_sides[k];
        if (g_gameMode == 13) {
            r = versus_clampedDiff(k);
            if (r < -1)
                p->i3c = 224;
            if (r < -3)
                p->i38 = 336;
        }
        side_initDirectorWork(((TaskRec *)p->w64[1])->p, k);
        for (m = 0; m < p->b05; m++) {
            if (g_gameMode == 13)
                id = ((m << 4) & 0x30) | ((k & 3) | ((k << 2) & 0xc)) | 0x100;
            else if (p->b0a == 1)
                id = ((m << 4) & 0x30) | ((k & 3) | ((k << 2) & 0xc)) | 0x100;
            else
                id = ((m << 4) & 0x30) | ((k & 3) | ((k << 2) & 0xc)) | 0x200;
            c = p->member[m].m01;
            a = (ActorI *)((TaskRec *)(&p->w64[2])[m])->p;
            a->id = id;
            a->hea = c;
            a->hec = 0;
            a->state = 0;
            a->flags490 = 0;
            a->flags494 = 0;
            a->flags498 = 0;
            a->flags49c = 0;
            t = (TaskRec *)p->memberPtr[m];
            a = (ActorI *)t->p;
            actor_initCommonWork(id, c, a);
            actor_setPosition(a, *(short *)&((int (*)[3])g_363e60)[k][m], 672);
            a->b08 = 0;
            a->f04 = gfx_nextObjDepth(a->id, a->b08);
            a->f90 = 2.0f;
            a->f94 = 2.0f;
            a->flags49c |= 0x100;
            a->b4a4 = actor_getCharBattleTable11Value(a->hea) >> 8;
            actor_initGaugeParams(id, c, a, k, m);
            a->b8c = 60;
            if (k == 0)
                a->b8c |= 2;
            gfx_initSpriteWorkWithData(a->a9c, s_3636e8, charRes_get(p->member[m].m01));
            actor_createStartPartners(t);
        }
        ((ActorI *)((TaskRec *)p->w64[0])->p)->b8c &= 3;
        side_updateTeamId(k);
    }

    if (g_gameMode == 8) {
        practice_applySideControl();
        practice_applyGaugeMode();
        practice_resetMemberHealth();
        g_9bdad8 = 0;
    }
    if (g_gameMode == 4 || g_gameMode == 5)
        snd_loadActiveCharaBanks();
    scene_change(scene_GamePlayFightStartLoop, arg);
}
