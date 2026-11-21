/* NON-MATCHING best attempt: best 93.6% (old saved file; this run 91.9% after updating it to current headers: g_9bc8a0..cc are now float in symbols.h, the arrays are g_bc11_0/g_bc1_0/g_bc7_0, 192da0 data are int stores, 0xff needs unsigned char *d). CW CSEs every constant 1 into s0 from the first volatile int store d+8=1 (frame 0x30, arg in s1); target uses li each time. Tried this run: distinct constant forms (1U, 1L, 1UL, (short)1, (char)1, (signed/unsigned char)1): folded first, no effect; 0..1 index loops for the 1905b0/190d20/192710 pairs: CW keeps real loops (81.2%). Untried: non-volatile int stores for d+8 (only the byte/short ones volatile), struct views per task type */
#include "symbols.h"

typedef struct { char pad[16]; unsigned char *data; } Task;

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
void FUN_0030f970(int arg)
{
    int i, j;
    volatile unsigned char *d;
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
        *(int *)task_create(FUN_00190c80, s_4036c8, 0x42, 4, 0)->data = 1U;
        d = task_create(FUN_001905b0, s_4036c8, 0x39, 0x14, 0)->data;
        d[5] = 0xff; d[6] = 0xff; d[7] = 0xff; d[8] = 0xff;
        *(volatile int *)(d + 0xc) = 0;
        d[0] = 0;
        *(volatile int *)(d + 0x10) = 0;
        d[1] = 0;
        d[2] = (unsigned char)1;
        d[3] = 0;
        d = task_create(FUN_001905b0, s_4036c8, 0x39, 0x14, 0)->data;
        d[5] = 0xff; d[6] = 0xff; d[7] = 0xff; d[8] = 0xff;
        *(volatile int *)(d + 0xc) = 0;
        d[0] = (signed char)1;
        *(volatile int *)(d + 0x10) = 0;
        d[1] = 0;
        d[2] = (signed char)1;
        d[3] = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00190d20, s_4036c8, 0x42, 4, 0)->data = 1L;
        d = task_create(FUN_001917c0, s_4036d0, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0;
        FUN_0014d180();
        d = task_create(FUN_00192710, s_4036d8, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0x40;
        d = task_create(FUN_00192710, s_4036d8, 0x39, 3, 0)->data;
        d[0] = (short)1;
        d[1] = 0x40;
        d = task_create(FUN_001918c0, s_4036e8, 0x39, 3, 0)->data;
        d[0] = 0;
        d[1] = 0;
        d = task_create(FUN_001918c0, s_4036f8, 0x39, 3, 0)->data;
        d[0] = (char)1;
        d[1] = 0;
        *(int *)task_create(FUN_00192da0, s_403708, 0x42, 4, 0)->data = 0;
        *(int *)task_create(FUN_00192da0, s_403710, 0x42, 4, 0)->data = 1UL;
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
