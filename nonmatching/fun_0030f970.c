/* NON-MATCHING best attempt: best 93.6% (saved code below, volatile d version); parked tier 2026-11-26: struct views per task type (TObj/TFade/TB3), non-volatile stores + pragma: peephole off (still CSEs 1 into s0, and adds andi 0xff before the g_9b4820 &1 test), opt_common_subs off 79.0% (still s0/s1 frame 0x30), opt_propagation off 85.3% (now also CSEs 0x416f3333 into s1, frame 0x40, loops get top tests). So CW keeps constants in saved regs across task_create calls whatever the pass; target rematerialises li/lui+ori each time. Untried: i18 as float 14.0f/14.95f stores, each task init as a separate static helper (inline vs not), opt_dead_assignments off */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_resetDepthCounters FUN_0012f960_shared_h
#define slots_releaseFirstSix FUN_0014d180_shared_h
#define hud_sideGaugeBarsTask FUN_00190c80_shared_h
#define FUN_00190d20 FUN_00190d20_shared_h
#define scene_GamePlayStartCtrlTask FUN_001917c0_shared_h
#define hud_sideMessageTask FUN_001918c0_shared_h
#define scene_GamePlayFightLoop FUN_0030ff20_shared_h
#define scene_GamePlayStartBgm FUN_00311090_shared_h
#define task_create task_create_shared_h
#define Task Task_shared_h
#include "symbols.h"
#undef gfx_resetDepthCounters
#undef slots_releaseFirstSix
#undef hud_sideGaugeBarsTask
#undef FUN_00190d20
#undef scene_GamePlayStartCtrlTask
#undef hud_sideMessageTask
#undef scene_GamePlayFightLoop
#undef scene_GamePlayStartBgm
#undef task_create
#undef Task

typedef struct { char pad[16]; unsigned char *data; } Task;

typedef struct { int a[12]; short s30; short s32; char b34; } Rec38;
typedef struct { int a[12]; char pad[12]; short s3c; short pad2; } Rec40;

extern Rec38 g_bc11_0[4];
extern Rec40 g_bc1_0[4][3];
extern Rec40 g_bc7_0[4][2];
extern char s_4036b8[], s_4036c0[], s_4036c8[], s_4036d0[], s_4036d8[];
extern char s_4036e8[], s_4036f8[], s_403708[], s_403710[];
extern void FUN_00190f30(void), FUN_001902f0(void), hud_sideGaugeBarsTask(void);
extern void hud_stockCtrlTask(void), FUN_00190d20(void), scene_GamePlayStartCtrlTask(void);
extern void hud_hitComboTask(void), hud_sideMessageTask(void), FUN_00192da0(void);
extern void scene_GamePlayFightLoop(int);
extern void gfx_resetDepthCounters(void);
extern void slots_releaseFirstSix(void);
extern void side_applyPendingTaskStates(int);
extern void scene_GamePlayStartBgm(int);
extern unsigned char g_9b4820;
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_0030f970 0x30F970, 1456 bytes */
void FUN_0030f970(int arg)
{
    int i, j;
    volatile unsigned char *d;
    Rec38 *r;
    Rec40 *q3, *q2;

    gfx_resetDepthCounters();
    if (g_1d4d918 & 2) {
        g_9bc8a0 = 0; g_9bc8a4 = 0; g_9bc8a8 = 0; g_9bc8ac = 0;
        g_9bc8b0 = 0; g_9bc8b4 = 0; g_9bc8b8 = 0; g_9bc8bc = 0;
        g_9bc8c0 = 0; g_9bc8c4 = 0; g_9bc8c8 = 0; g_9bc8cc = 0;
        g_9bc8dc = 0;
        r = g_bc11_0;
        q3 = g_bc1_0[0];
        q2 = g_bc7_0[0];
        for (i = 0; i < 4; i++, r++, q3 += 3, q2 += 2) {
            r->a[0] = 0; r->a[1] = 0; r->a[2] = 0; r->a[3] = 0;
            r->a[4] = 0; r->a[5] = 0; r->a[6] = 0; r->a[7] = 0;
            r->a[8] = 0; r->a[9] = 0; r->a[10] = 0; r->a[11] = 0;
            r->s30 = 0; r->s32 = 0; r->b34 = 0;
            for (j = 0; j < 3; j++) {
                Rec40 *q = &q3[j];
                q->a[0] = 0; q->a[1] = 0; q->a[2] = 0; q->a[3] = 0;
                q->a[4] = 0; q->a[5] = 0; q->a[6] = 0; q->a[7] = 0;
                q->a[8] = 0; q->a[9] = 0; q->a[10] = 0; q->a[11] = 0;
                q->s3c = 0;
            }
            for (j = 0; j < 2; j++) {
                Rec40 *q = &q2[j];
                q->a[0] = 0; q->a[1] = 0; q->a[2] = 0; q->a[3] = 0;
                q->a[4] = 0; q->a[5] = 0; q->a[6] = 0; q->a[7] = 0;
                q->a[8] = 0; q->a[9] = 0; q->a[10] = 0; q->a[11] = 0;
                q->s3c = 0;
            }
        }
        d = task_create(FUN_00190f30, s_4036b8, 0x42, 0xbc, 0)->data;
        *(volatile int *)(d + 8) = 0;
        *(volatile short *)(d + 0x14) = 0x100;
        *(volatile short *)(d + 0x16) = -0x80;
        *(volatile int *)(d + 0x18) = 0x41600000;
        *(volatile int *)(d + 0xc) = -1;
        d[0xb8] = 0;
        d[0xba] = 0;
        d = task_create(FUN_001902f0, s_4036c0, 0x39, 0xbc, 0)->data;
        *(volatile int *)(d + 8) = 0;
        *(volatile short *)(d + 0x14) = -0x128;
        *(volatile short *)(d + 0x16) = 0x10;
        *(volatile int *)(d + 0x18) = 0x416f3333;
        *(volatile int *)(d + 0xc) = -1;
        d[0xb8] = 0;
        *(volatile int *)task_create(hud_sideGaugeBarsTask, s_4036c8, 0x42, 4, 0)->data = 0;
        d = task_create(FUN_001902f0, s_4036c0, 0x39, 0xbc, 0)->data;
        *(volatile int *)(d + 8) = 1;
        *(volatile short *)(d + 0x14) = 0x280;
        *(volatile short *)(d + 0x16) = 0x10;
        *(volatile int *)(d + 0x18) = 0x416f3333;
        *(volatile int *)(d + 0xc) = -1;
        d[0xb8] = 0;
        *(int *)task_create(hud_sideGaugeBarsTask, s_4036c8, 0x42, 4, 0)->data = 1U;
        d = task_create(hud_stockCtrlTask, s_4036c8, 0x39, 0x14, 0)->data;
        d[5] = 0xff; d[6] = 0xff; d[7] = 0xff; d[8] = 0xff;
        *(volatile int *)(d + 0xc) = 0;
        d[0] = 0;
        *(volatile int *)(d + 0x10) = 0;
        d[1] = 0;
        d[2] = (unsigned char)1;
        d[3] = 0;
        d = task_create(hud_stockCtrlTask, s_4036c8, 0x39, 0x14, 0)->data;
        d[5] = 0xff; d[6] = 0xff; d[7] = 0xff; d[8] = 0xff;
        *(volatile int *)(d + 0xc) = 0;
        d[0] = (signed char)1;
        *(volatile int *)(d + 0x10) = 0;
        d[1] = 0;
        d[2] = (signed char)1;
        d[3] = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 1L;
        d = task_create(scene_GamePlayStartCtrlTask, s_4036d0, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0;
        slots_releaseFirstSix();
        d = task_create(hud_hitComboTask, s_4036d8, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0x40;
        d = task_create(hud_hitComboTask, s_4036d8, 0x39, 3, 0)->data;
        d[0] = (short)1;
        d[1] = 0x40;
        d = task_create(hud_sideMessageTask, s_4036e8, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0;
        d = task_create(hud_sideMessageTask, s_4036f8, 0x39, 3, 0)->data;
        d[0] = (char)1;
        d[1] = 0;
        *(int *)task_create(FUN_00192da0, s_403708, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00192da0, s_403710, 0x42, 4, 0)->data = 1UL;
        scene_change(scene_GamePlayFightLoop, arg);
    }
    side_applyPendingTaskStates(arg);
    if (g_9b4820 & 1) {
        if (!(g_1d4d918 & 1)) {
            scene_GamePlayStartBgm(1);
        }
        g_1d4d918 |= 1;
        g_9b4820 |= 2;
    }
}
