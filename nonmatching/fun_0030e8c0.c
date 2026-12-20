/* NON-MATCHING best attempt: 2026-12-18 (fn.py explain on FUN_0030e8d0 + similar.py ref FUN_0030da70, 0.689): best 98.8%: the 2-side task_create loop in the sibling's form (id = (i << 2) & 0xc; base = (i & 3) | id; p = &g_sides[i]; *(unsigned char *)t->data = base | 0x100; inner ids from base) 98.6 -> 98.8. Left (explain): the first 8-store loop's i gets a0 (target a1); the j <= 15 zeroing loop's pointer copy @301 gets t7 (target s2, callee-saved: in the target a t-register is busy there); @371 t6/t7. Tried for the first loop: p,i order, p set before the loop, g_sides[i] indexing: no gain. Note: explain/colorsolve on this unit need the second function (explain.py 0x30e8d0 --size 4256 --src ...; colorsolve.py picks the first function of the log). | earlier: best 98.6% (size now equal 4256): 97.0 -> 98.0% inlining base=(i&3)|((i*4)&0xc) in the last 2-side loop (target hoists it to the inner-loop preheader, after the b05 guard) and tbl as ((short(*)[3][2])g_363e60)[i][m][0] (fixes 0xd0/0xe0 spill slots and IV order); 98.1% inlining base in the create loop too (fixes or-operand order); 98.4% indexing p->member[p->b28] (not c) in the playStyle==2 >=0 path (removes both extra andi); 98.6% for(i=0,p=g_sides;..;i++,p++) in mode-8 loop. Left: p/i register swap in mode-8 loop (a0/a1) and 4-side loop (t5/t7 + g_sides lui/addiu order), p/m swap in create loop (s2/s5), last-loop register colouring (p s3, i s5, m s4 in target). 'or s0,v0' operand swap was not fixed by writing base first. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_nextObjDepth FUN_0012f9c0_shared_h
#define side_setRandomCpuTripleChara FUN_0013b5e0_shared_h
#define actor_updateListedFacing FUN_0014a930_shared_h
#define stage_createTasks FUN_00150cc0_shared_h
#define gfx_clearSpriteGroupQueue FUN_00152290_shared_h
#define stage_loadRandomOther FUN_00154680_shared_h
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
#define practice_applySideControl FUN_0033a790_shared_h
#define practice_resetMemberHealth FUN_0033a950_shared_h
#define practice_applyRandomTeams FUN_0033e170_shared_h
#define cam_resetScroll cam_resetScroll_shared_h
#define practice_applyGaugeMode practice_applyGaugeMode_shared_h
#define practice_pickRandomStage practice_pickRandomStage_shared_h
#define sides_getB06Mask sides_getB06Mask_shared_h
#define task_create task_create_shared_h
#define Task Task_shared_h
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_nextObjDepth FUN_0012f9c0_shared_h
#define side_setRandomCpuTripleChara FUN_0013b5e0_shared_h
#define actor_updateListedFacing FUN_0014a930_shared_h
#define stage_createTasks FUN_00150cc0_shared_h
#define gfx_clearSpriteGroupQueue FUN_00152290_shared_h
#define stage_loadRandomOther FUN_00154680_shared_h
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
#define sides_getCpuMask FUN_0018a1c0_shared_h
#define side_updateTeamId FUN_0018b7c0_shared_h
#define actor_getCharBattleTable11Value FUN_0018e2e0_shared_h
#define actor_runCollisionPass FUN_001940f0_shared_h
#define director_resetSlots FUN_00322b60_shared_h
#define practice_applySideControl FUN_0033a790_shared_h
#define practice_resetMemberHealth FUN_0033a950_shared_h
#define practice_applyRandomTeams FUN_0033e170_shared_h
#define cam_resetScroll cam_resetScroll_shared_h
#define practice_applyGaugeMode practice_applyGaugeMode_shared_h
#define practice_pickRandomStage practice_pickRandomStage_shared_h
#define sides_getB06Mask sides_getB06Mask_shared_h
#define task_create task_create_shared_h
#define Task Task_shared_h
#include "symbols.h"
#undef gfx_nextObjDepth
#undef side_setRandomCpuTripleChara
#undef actor_updateListedFacing
#undef stage_createTasks
#undef gfx_clearSpriteGroupQueue
#undef stage_loadRandomOther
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
#undef sides_getCpuMask
#undef side_updateTeamId
#undef actor_getCharBattleTable11Value
#undef actor_runCollisionPass
#undef director_resetSlots
#undef practice_applySideControl
#undef practice_resetMemberHealth
#undef practice_applyRandomTeams
#undef cam_resetScroll
#undef practice_applyGaugeMode
#undef practice_pickRandomStage
#undef sides_getB06Mask
#undef task_create
#undef Task
#undef gfx_nextObjDepth
#undef side_setRandomCpuTripleChara
#undef actor_updateListedFacing
#undef stage_createTasks
#undef gfx_clearSpriteGroupQueue
#undef stage_loadRandomOther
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
#undef practice_applySideControl
#undef practice_resetMemberHealth
#undef practice_applyRandomTeams
#undef cam_resetScroll
#undef practice_applyGaugeMode
#undef practice_pickRandomStage
#undef sides_getB06Mask
#undef task_create
#undef Task
#include "../include/scene.h"
#include "../include/settings.h"
#include "../include/challenge.h"
#include "../include/practice.h"

typedef struct { char pad[16]; void *data; } Task;

typedef struct Obj {
    unsigned char pad00[4];
    float f04;
    unsigned char b08;
    unsigned char pad09[0x8c - 0x09];
    unsigned char b8c;
    unsigned char pad8d[0x90 - 0x8d];
    int i90;
    int i94;
    unsigned char pad98[0x9c - 0x98];
    char s9c[0xdc - 0x9c];
    unsigned int id;
    unsigned char pade0[0xea - 0xe0];
    unsigned short hea;
    short hec;
    unsigned char padee[0x48c - 0xee];
    int w48c[4];
    unsigned int w49c;
    unsigned char pad4a0[4];
    unsigned char b4a4;
} Obj;

extern int g_1dc0398;
extern signed char g_9bd9f8;
extern unsigned char g_9bda50;
extern volatile short g_9bda62;
extern short g_9bda64;
extern short g_9bda66;
extern short g_9bda68;
extern int g_9ba1f8;
extern unsigned char g_415c58;
extern unsigned char g_415c50;
extern signed char g_9bda08;
extern signed char g_3c0770[][2];
extern signed char g_3c0730[][8];
extern short g_9bd9b8;
extern unsigned char g_9bcec0;
extern char s_403628[];
extern char s_403630[];
extern char s_3636e8[];

extern int sides_getCpuMask(void);
extern void FUN_0013b460(void);
extern void side_setRandomCpuTripleChara(void);
extern void stage_loadRandomOther(void);
extern void side_resetByMode(void);
extern void practice_pickRandomStage(void);
extern int sides_getB06Mask(void);
extern void practice_applyRandomTeams(unsigned char a);
extern void stage_createTasks(void);
extern void cam_resetScroll(void);
extern void actor_resetDrawQueue(void);
extern void gfx_clearSpriteGroupQueue(void);
extern void actor_clearLinkedPairs(void);
extern void FUN_0017dba0(void);
extern void FUN_0012e930(void);
extern void director_resetSlots(void);
extern void fillFloatRamp(float a, float b, int c, int d);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void gfx_createSlideBoxPair(unsigned char idx, int arg);
extern void FUN_0012f7f0(void);
extern int *aft_createCtrlTask(Task *t, int id);
extern void side_initDirectorWork(void *a, int b);
extern void actor_initCommonWork(int a, int b, Obj *p);
extern void actor_setPosition(Obj *p, short a, short b);
extern float gfx_nextObjDepth(unsigned a, unsigned char b);
extern int actor_getCharBattleTable11Value(unsigned short a);
extern void actor_initGaugeParams(int a, int b, Obj *p, unsigned char c, unsigned char d);
extern char *charRes_get(unsigned short a);
extern void gfx_initSpriteWorkWithData(void *a, void *b, void *c);
extern void actor_createStartPartners(Task *t);
extern void side_updateTeamId(int a);
extern void practice_applySideControl(void);
extern void practice_applyGaugeMode(void);
extern void practice_resetMemberHealth(void);

extern void actor_updateLinkedPairs(void);
extern void actor_applyMirrorOffsets(void);
extern void obj_applyWorldShiftWithCam(void);
extern void FUN_0031ff90(void);
extern void FUN_00161680(void);
extern void actor_updateStageHalfFlags(void);
extern void FUN_0017f2d0(void);
extern void actor_updateListedFacing(void);
extern void obj_applyWorldShiftAndClear(void);
extern void actor_runCollisionPass(void);
extern void actor_updateGuardInputs(void);
extern void com_updateMemberControl(void);
extern void side_ageH12Flags(void);
extern void actor_updatePartner(void);
extern void FUN_00141cf0(void);
extern void FUN_0030f970(int);

void FUN_0030e8d0(int p);

/* FUN_0030e8c0 0x30E8C0: thunk, registers the scene function at 0x30E8D0 */
void FUN_0030e8c0(int p)
{
    scene_change(FUN_0030e8d0, p);
}

/* 0x30E8D0 scene init, 4256 bytes */
void FUN_0030e8d0(int arg)
{
    Side *p;
    int i;
    int m;
    int j;
    int sel;
    int id;
    int base;
    unsigned char r;
    unsigned char w;
    Task *t;
    Obj *o;
    Obj *d;
    short *tbl;
    unsigned char c;
    unsigned char o0;
    short *s;
    int n;
    int v;
    int k;

    sel = 0;
    g_1dc0398 = 0;
    task_initPool();
    slots_releaseAll();
    if (g_settings.playStyle == 3) {
        g_9bd9f8++;
        if (g_9bd9f8 > 64) {
            g_9bd9f8 = 64;
        }
        g_9bda10++;
        if (g_9bda10 > 999) {
            g_9bda10 = 999;
        }
        r = sides_getCpuMask();
        w = (r & 1) != 0;
        if (g_gameMode == 7) {
            g_sides[g_9e9720].h14++;
            side_setChallengeCpuTripleChara();
        } else {
            g_sides[w].h14 = g_9bda10;
            FUN_0013b460();
            side_setRandomCpuTripleChara();
        }
        stage_loadRandomOther();
        side_resetByMode();
    }
    if (g_gameMode == 8) {
        g_1dde8d0 = 0;
        practice_pickRandomStage();
        practice_applyRandomTeams(sides_getB06Mask());
        for (i = 0, p = g_sides; i < 2; i++, p++) {
            for (m = 0; m < 3; m++) {
                p->member[m].s08 = 112;
            }
        }
    }
    stage_createTasks();
    cam_resetScroll();
    g_9bda50 = 3;
    g_9bda60 = 99;
    g_9bda66 = 0;
    g_9bda68 = 0;
    o0 = g_settings.arcadeMode;
    if (o0 == 1) {
        switch (g_gameOpts.o2) {
        case 0:
            g_9bda62 = g_9bda64 = 126;
            break;
        case 1:
            g_9bda62 = g_9bda64 = 108;
            break;
        case 2:
        default:
            g_9bda62 = g_9bda64 = 90;
            break;
        case 3:
            g_9bda62 = g_9bda64 = 72;
            break;
        case 4:
            g_9bda62 = g_9bda64 = 54;
            break;
        case 5:
            g_9bda62 = g_9bda64 = -1;
            break;
        }
    } else {
        switch (g_gameOpts.o2) {
        case 0:
            g_9bda62 = g_9bda64 = 134;
            break;
        case 1:
            g_9bda62 = g_9bda64 = 126;
            break;
        case 2:
        default:
            g_9bda62 = g_9bda64 = 108;
            break;
        case 3:
            g_9bda62 = g_9bda64 = 90;
            break;
        case 4:
            g_9bda62 = g_9bda64 = 72;
            break;
        case 5:
            g_9bda62 = g_9bda64 = -1;
            break;
        }
    }
    switch (g_gameMode) {
    case 8:
    case 14:
    case 6:
        g_9bda62 = g_9bda64 = -1;
        break;
    case 7:
        if (g_challenge.h3a == -1) {
            g_9bda60 = 99;
            g_9bda62 = g_9bda64 = -1;
        } else {
            g_9bda60 = g_challenge.h3a;
            g_9bda62 = g_9bda64 = 90;
        }
        break;
    case 13:
        if (o0 == 1) {
            g_9bda62 = g_9bda64 = 90;
        } else {
            g_9bda62 = g_9bda64 = 108;
        }
        break;
    }
    if (g_9bda00 == -1 && g_9bda62 >= 0) {
        g_9bda60 = 50;
    }
    if (g_settings.opt3 == 0 && g_gameMode != 7 && g_sides[0].b05 != g_sides[1].b05) {
        g_9bda62 = g_9bda64 = -1;
    }
    actor_resetDrawQueue();
    gfx_clearSpriteGroupQueue();
    actor_clearLinkedPairs();
    FUN_0017dba0();
    fx_resetScreenDimState_2();
    g_9ba1f8 = 0;
    FUN_0012e930();

    p = g_sides;
    for (i = 0; i < 4; i++) {
        p->b50 &= ~8;
        p->b06 = 85;
        p->b07 = 0;
        p->b08 = 0;
        p->flags0c = 0;
        p->h12 = 0;
        if (g_settings.playStyle == 2) {
            c = p->b28;
            if (g_9bda00 != -1) {
                s = &p->member[p->b28].s08;
                if (*s >= 0) {
                    *s += 28;
                    if (*s > 112) {
                        *s = 112;
                    }
                } else {
                    p->b28 = p->b29;
                    p->b29 = p->b2a;
                    p->b2a = c;
                    c = p->b28;
                }
            } else {
                p->member[c].s08 = 56;
            }
        } else if (g_settings.playStyle == 1) {
            c = p->b28;
            if (g_9bda00 != -1) {
                p->member[c].s08 = 112;
            } else {
                p->member[c].s08 = 56;
            }
        } else if (g_settings.playStyle == 3) {
            c = p->b28;
            if (g_9bdb10 & (1 << i)) {
                switch (p->b2b) {
                case 0:
                    p->member[c].s08 += 14;
                    break;
                case 1:
                    p->member[c].s08 += 28;
                    break;
                case 2:
                    p->member[c].s08 += 56;
                    break;
                case 3:
                    p->member[c].s08 += 74;
                    break;
                }
                s = &p->member[c].s08;
                if (*s > 112) {
                    *s = 112;
                }
            } else {
                p->member[c].s08 = 112;
            }
        } else {
            c = p->b28;
        }
        p->b03 = c;
        p->w64[0] = 0;
        p->w64[1] = 0;
        for (m = 0; m < 3; m++) {
            ((int *)p->w64)[m + 2] = 0;
            p->memberPtr[m] = 0;
            p->objTbl[m] = 0;
            p->member[m].m18 = 0;
            p->member[m].m19 = 0;
        }
        for (j = 0; j < 6; j++) {
            p->w90[j] = 0;
            p->wa8[j] = 0;
        }
        for (j = 0; j <= 15; j++) {
            p->wc0[j] = 0;
            p->w100[j] = 0;
        }
        if (p->b0a == 1) {
            sel = i;
        }
        p++;
    }
    side_resetByMode();
    g_9bdb00 = 0;
    g_1d4d918 = 0;
    g_9bb830[0] = 0;
    g_9bb831 = 0;
    director_resetSlots();
    fillFloatRamp(3.0f, 0.01f, 1, 5);
    fillFloatRamp(15.0f, 0.01f, 6, 100);
    fillFloatRamp(2.6f, 0.0001f, 256, 300);
    if (g_gameMode == 6 || g_gameMode == 14) {
        g_415c60 = 0;
        if (g_9bd9f8 >= 64) {
            g_415c58 = 7;
            g_415c50 = 7;
        } else {
            g_415c58 = g_9bd9f8 / 8;
            g_415c50 = g_9bd9f8 % 8;
        }
    } else if (g_gameMode == 7) {
        g_415c60 = 0;
        g_415c58 = g_challenge.b45;
        g_415c50 = g_challenge.b46;
    } else {
        g_415c60 = 0;
        g_415c58 = g_gameOpts.o1;
        if (g_sceneId == 0x102) {
            g_415c50 = 3;
        } else {
            n = g_9bda90[sel] * g_3c0770[g_9bda08][0];
            if (n <= g_3c0770[g_9bda08][1]) {
                n = g_3c0770[g_9bda08][1];
            }
            g_415c68 = n;
            v = n + g_3c0730[g_415c58][g_9bd9f8];
            if (v < 0) {
                v = 0;
            }
            if (v > 7) {
                v = 7;
            }
            g_415c50 = v;
        }
    }
    g_9bd9b8 = 0;
    g_9bcec0 = 0;
    g_9b4510 = 0;
    g_9b4508 = 0;
    task_create(actor_updateLinkedPairs, s_403628, 36, 0, 0);
    task_create(actor_applyMirrorOffsets, s_403628, 36, 0, 0);
    task_create(obj_applyWorldShiftWithCam, s_403628, 36, 0, 0);
    task_create(FUN_0031ff90, s_403628, 36, 0, 0);
    task_create(FUN_00161680, s_403628, 36, 0, 0);
    task_create(actor_updateStageHalfFlags, s_403628, 36, 0, 0);
    task_create(FUN_0017f2d0, s_403628, 36, 0, 0);
    task_create(actor_updateListedFacing, s_403628, 38, 0, 0);
    task_create(obj_applyWorldShiftAndClear, s_403628, 56, 0, 0);
    task_create(actor_runCollisionPass, s_403628, 56, 0, 0);
    task_create(actor_updateGuardInputs, s_403628, 18, 0, 0);
    gfx_createSlideBoxPair(1, arg);
    p = g_sides;
    for (i = 0; i < 4; i++) {
        for (m = 0; m < 3; m++) {
            p->member[m].s0a = p->member[m].s08;
            p->member[m].stunGauge = 112;
            p->member[m].guardGauge = 112;
        }
        p++;
    }
    FUN_0012f7f0();

    for (i = 0; i < 2; i++) {
        t = task_create(com_updateMemberControl, s_403628, i + 2, 2, 0);
        *(short *)t->data = i;
        t = task_create(side_ageH12Flags, s_403630, i + 6, 1, 0);
        id = (i << 2) & 0xc;
        base = (i & 3) | id;
        p = &g_sides[i];
        *(unsigned char *)t->data = base | 0x100;
        p->w64[1] = (int)task_create((void (*)(void))g_363c40[0], s_403628, i + 10, 36, 0);
        for (m = 0; m < p->b05; m++) {
            if (g_gameMode == 13)
                id = ((m << 4) & 0x30) | base | 0x100;
            else if (p->b0a == 1)
                id = ((m << 4) & 0x30) | base | 0x100;
            else
                id = ((m << 4) & 0x30) | base | 0x200;
            p->memberPtr[m - 3] = (int *)task_create(actor_updatePartner, s_403628, i + 14, 1548, 0);
            p->memberPtr[m] = (int *)task_create(FUN_00141cf0, s_403628, i + 19, 1548, 0);
            p->objTbl[m] = aft_createCtrlTask((Task *)p->memberPtr[m], id);
        }
        p->w64[0] = (int)p->memberPtr[p->b03];
    }

    p = g_sides;
    for (i = 0; i < 2; i++) {
        side_initDirectorWork(((Task *)p->w64[1])->data, i);
        for (m = 0; m < p->b05; m++) {
            if (g_gameMode == 13) {
                id = ((m * 16) & 0x30) | ((i & 3) | ((i * 4) & 0xc)) | 0x100;
            } else if (p->b0a == 1) {
                id = ((m * 16) & 0x30) | ((i & 3) | ((i * 4) & 0xc)) | 0x100;
            } else {
                id = ((m * 16) & 0x30) | ((i & 3) | ((i * 4) & 0xc)) | 0x200;
            }
            d =((Task *)p->memberPtr[m - 3])->data;
            c = p->member[m].m01;
            d->id = id;
            d->hea = c;
            d->hec = 0;
            d->w48c[0] = 0;
            d->w48c[1] = 0;
            d->w48c[2] = 0;
            d->w48c[3] = 0;
            d->w49c = 0;
            t = (Task *)p->memberPtr[m];
            o = t->data;
            actor_initCommonWork(id, c, o);
            actor_setPosition(o, ((short (*)[3][2])g_363e60)[i][m][0], 672);
            o->b08 = 0;
            o->f04 = gfx_nextObjDepth(o->id, o->b08);
            *(float *)&o->i90 = 2.0f;
            *(float *)&o->i94 = 2.0f;
            o->w49c |= 0x100;
            o->b4a4 = (short)actor_getCharBattleTable11Value(o->hea) >> 8;
            actor_initGaugeParams(id, c, o, i, m);
            o->b8c = 60;
            if (i == 0) {
                o->b8c |= 2;
            }
            gfx_initSpriteWorkWithData(o->s9c, s_3636e8, charRes_get(p->member[m].m01));
            actor_createStartPartners(t);
        }
        d = ((Task *)p->w64[0])->data;
        d->b8c &= 3;
        side_updateTeamId(i);
        p++;
    }
    if (g_gameMode == 8) {
        practice_applySideControl();
        practice_applyGaugeMode();
        practice_resetMemberHealth();
        g_9bdad8 = 0;
    }
    if (g_gameMode == 4 || g_gameMode == 5) {
        snd_loadActiveCharaBanks();
    }
    scene_change(FUN_0030f970, arg);
}

