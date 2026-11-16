/* NON-MATCHING best attempt: best 93.6%: CW hoists constant 1 into s0 across task_create calls (extra saved reg, frame 0x30 vs 0x20); target uses li each time. Tried: pointer loops, Rec40 pad layout, volatile data stores. Untried: other constant-forms for the 1s */
#include "symbols.h"

typedef struct { char pad[16]; char *data; } Task;

typedef struct { int a[12]; short s30; short s32; char b34; } Rec38;
typedef struct { int a[12]; char pad[12]; short s3c; short pad2; } Rec40;

extern int g_9bc8a0, g_9bc8a4, g_9bc8a8, g_9bc8ac, g_9bc8b0, g_9bc8b4;
extern int g_9bc8b8, g_9bc8bc, g_9bc8c0, g_9bc8c4, g_9bc8c8, g_9bc8cc;
extern short g_9bc8dc;
extern Rec38 g_9bc8e0[4];
extern Rec40 D_9bcbc0[4][3];
extern Rec40 D_9BC9C0[4][2];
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
void FUN_0030f970(int arg)
{
    int i, j;
    volatile char *d;
    Rec38 *r;
    Rec40 *q3, *q2;

    FUN_0012f960();
    if (g_1d4d918 & 2) {
        g_9bc8a0 = 0; g_9bc8a4 = 0; g_9bc8a8 = 0; g_9bc8ac = 0;
        g_9bc8b0 = 0; g_9bc8b4 = 0; g_9bc8b8 = 0; g_9bc8bc = 0;
        g_9bc8c0 = 0; g_9bc8c4 = 0; g_9bc8c8 = 0; g_9bc8cc = 0;
        g_9bc8dc = 0;
        r = g_9bc8e0;
        q3 = D_9bcbc0[0];
        q2 = D_9BC9C0[0];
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
        *(volatile int *)task_create(FUN_00190c80, s_4036c8, 0x42, 4, 0)->data = 0;
        d = task_create(FUN_001902f0, s_4036c0, 0x39, 0xbc, 0)->data;
        *(volatile int *)(d + 8) = 1;
        *(volatile short *)(d + 0x14) = 0x280;
        *(volatile short *)(d + 0x16) = 0x10;
        *(volatile int *)(d + 0x18) = 0x416f3333;
        *(volatile int *)(d + 0xc) = -1;
        d[0xb8] = 0;
        *(int *)task_create(FUN_00190c80, s_4036c8, 0x42, 4, 0)->data = 1;
        d = task_create(FUN_001905b0, s_4036c8, 0x39, 0x14, 0)->data;
        d[5] = 0xff; d[6] = 0xff; d[7] = 0xff; d[8] = 0xff;
        *(volatile int *)(d + 0xc) = 0;
        d[0] = 0;
        *(volatile int *)(d + 0x10) = 0;
        d[1] = 0;
        d[2] = 1;
        d[3] = 0;
        d = task_create(FUN_001905b0, s_4036c8, 0x39, 0x14, 0)->data;
        d[5] = 0xff; d[6] = 0xff; d[7] = 0xff; d[8] = 0xff;
        *(volatile int *)(d + 0xc) = 0;
        d[0] = 1;
        *(volatile int *)(d + 0x10) = 0;
        d[1] = 0;
        d[2] = 1;
        d[3] = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 1;
        d = task_create(FUN_001917c0, s_4036d0, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0;
        FUN_0014d180();
        d = task_create(FUN_00192710, s_4036d8, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0x40;
        d = task_create(FUN_00192710, s_4036d8, 0x39, 3, 0)->data;
        d[0] = 1;
        d[1] = 0x40;
        d = task_create(FUN_001918c0, s_4036e8, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0;
        d = task_create(FUN_001918c0, s_4036f8, 0x39, 3, 0)->data;
        d[0] = 1;
        d[1] = 0;
        d = task_create(FUN_00192da0, s_403708, 0x42, 4, 0)->data;
        d[0] = 0;
        d = task_create(FUN_00192da0, s_403710, 0x42, 4, 0)->data;
        d[0] = 1;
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
