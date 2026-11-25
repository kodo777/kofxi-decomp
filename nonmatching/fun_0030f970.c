/* NON-MATCHING best attempt: best 93.6% (saved); parked tier 2026-11-26: struct views per task type (TObj/TFade/TB3), non-volatile stores + pragma: peephole off (still CSEs 1 into s0, and adds andi 0xff before the g_9b4820 &1 test), opt_common_subs off 79.0% (still s0/s1 frame 0x30), opt_propagation off 85.3% (now also CSEs 0x416f3333 into s1, frame 0x40, loops get top tests). So CW keeps constants in saved regs across task_create calls whatever the pass; target rematerialises li/lui+ori each time. Untried: i18 as float 14.0f/14.95f stores, each task init as a separate static helper (inline vs not), opt_dead_assignments off */
#include "symbols.h"

typedef struct {
    int i0, i4, i8, ic;
    char pad10[4];
    short h14, h16;
    int i18;
    char pad1c[0x9c];
    unsigned char bb8, bb9, bba, bbb;
} TObj;
typedef struct { unsigned char b[9]; char pad9[3]; int ic, i10; } TFade;
typedef struct { unsigned char b0, b1, b2; } TB3;
typedef struct { char pad[16]; void *data; } Task;

typedef struct { int a[12]; short s30; short s32; char b34; } Rec38;
typedef struct { int a[12]; char pad[12]; short s3c; short pad2; } Rec40;

extern Rec38 g_bc11_0[4];
extern Rec40 g_bc1_0[4][3];
extern Rec40 g_bc7_0[4][2];
extern char s_4036b8[], s_4036c0[], s_4036c8[], s_4036d0[], s_4036d8[];
extern char s_4036e8[], s_4036f8[], s_403708[], s_403710[];
extern void FUN_00190f30(void), FUN_001902f0(void), FUN_00190c80(void);
extern void FUN_001905b0(void), FUN_00190d20(void), FUN_001917c0(void);
extern void FUN_00192710(void), FUN_001918c0(void), FUN_00192da0(void);
extern void FUN_0030ff20(int);
extern void FUN_0012f960(void);
extern void FUN_0014d180(void);
extern void FUN_0017db00(int);
extern void FUN_00311090(int);
extern unsigned char g_9b4820;
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_0030f970 0x30F970, 1456 bytes */
#pragma push
#pragma opt_propagation off
void FUN_0030f970(int arg)
{
    int i, j;
    TObj *o;
    TFade *f;
    TB3 *b;
    Rec38 *r;
    Rec40 *q3, *q2;

    FUN_0012f960();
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
        o = task_create(FUN_00190f30, s_4036b8, 0x42, 0xbc, 0)->data;
        o->i8 = 0;
        o->h14 = 0x100;
        o->h16 = -0x80;
        o->i18 = 0x41600000;
        o->ic = -1;
        o->bb8 = 0;
        o->bba = 0;
        o = task_create(FUN_001902f0, s_4036c0, 0x39, 0xbc, 0)->data;
        o->i8 = 0;
        o->h14 = -0x128;
        o->h16 = 0x10;
        o->i18 = 0x416f3333;
        o->ic = -1;
        o->bb8 = 0;
        *(int *)task_create(FUN_00190c80, s_4036c8, 0x42, 4, 0)->data = 0;
        o = task_create(FUN_001902f0, s_4036c0, 0x39, 0xbc, 0)->data;
        o->i8 = 1;
        o->h14 = 0x280;
        o->h16 = 0x10;
        o->i18 = 0x416f3333;
        o->ic = -1;
        o->bb8 = 0;
        *(int *)task_create(FUN_00190c80, s_4036c8, 0x42, 4, 0)->data = 1;
        f = task_create(FUN_001905b0, s_4036c8, 0x39, 0x14, 0)->data;
        f->b[5] = 0xff; f->b[6] = 0xff; f->b[7] = 0xff; f->b[8] = 0xff;
        f->ic = 0;
        f->b[0] = 0;
        f->i10 = 0;
        f->b[1] = 0;
        f->b[2] = 1;
        f->b[3] = 0;
        f = task_create(FUN_001905b0, s_4036c8, 0x39, 0x14, 0)->data;
        f->b[5] = 0xff; f->b[6] = 0xff; f->b[7] = 0xff; f->b[8] = 0xff;
        f->ic = 0;
        f->b[0] = 1;
        f->i10 = 0;
        f->b[1] = 0;
        f->b[2] = 1;
        f->b[3] = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 1;
        b = task_create(FUN_001917c0, s_4036d0, 0x39, 3, 0)->data;
        b->b0 = 0;
        b->b1 = 0;
        FUN_0014d180();
        b = task_create(FUN_00192710, s_4036d8, 0x39, 3, 0)->data;
        b->b0 = 0;
        b->b1 = 0x40;
        b = task_create(FUN_00192710, s_4036d8, 0x39, 3, 0)->data;
        b->b0 = 1;
        b->b1 = 0x40;
        b = task_create(FUN_001918c0, s_4036e8, 0x39, 3, 0)->data;
        b->b0 = 0;
        b->b1 = 0;
        b = task_create(FUN_001918c0, s_4036f8, 0x39, 3, 0)->data;
        b->b0 = 1;
        b->b1 = 0;
        *(int *)task_create(FUN_00192da0, s_403708, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00192da0, s_403710, 0x42, 4, 0)->data = 1;
        scene_change(FUN_0030ff20, arg);
    }
    FUN_0017db00(arg);
    if (g_9b4820 & 1) {
        if (!(g_1d4d918 & 1)) {
            FUN_00311090(1);
        }
        g_1d4d918 |= 1;
        g_9b4820 |= 2;
    }
}
#pragma pop
