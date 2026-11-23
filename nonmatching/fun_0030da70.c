/* NON-MATCHING best attempt: best 99.3%: whole fn written, same size (3664). Left: reg alloc only. (1) mode 6/14 / 7 / else block of g_415c58/50: target a0/a1 for g_challenge.b45/b46 and a0=g_gameOpts.o1, a1=sceneId, a2=g_9bda08 idx; ours one reg shifted (try a u8 local for o1, or g_415c58 = o1 then index by g_415c58). (2) perSide[i] is lh in target, ours lhu with u16 member and (short) cast: needs a short view without breaking g_challenge+0 base/0x3c offset form. (3) 2-side task loop: base=(i&3)|((i<<2)&0xc) operands evaluated in other order (target andi 0xc first). (4) last 2-side actor loop: target s5=i, s3=side ptr, s4=j, s2=j*16, s6=member ptr(+0x20), s7=word ptr(+4); ours i/ptr and s6/s7 swapped. Done: switch(mode){case 8: case 14: case 6:..; case 7:..; case 13:..} (CW emits compares in reverse label order) and s=&g_sides[i] inside loop instead of s++ IV (98.6->99.3); g_9f9780 was a wrong symbol: mode is g_gameMode (0x9E9780); g_settings.opt0/opt3, g_gameOpts.o1/o2; Side.i4c/w90 added to scene.h */
/* FUN_0030da70 0x30DA70, 3664 bytes: battle scene init (scene fn, called through scene_change) */
#include "symbols.h"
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
extern short g_9bda62, g_9bda64, g_9bda66, g_9bda68;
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

extern void FUN_00150cc0(void);
extern void cam_resetScroll(void);
extern void FUN_001738a0(void);
extern void FUN_00152290(void);
extern void FUN_0017e850(void);
extern void FUN_0017dba0(void);
extern void FUN_0012e930(void);
extern void FUN_00322b60(void);
extern void fillFloatRamp(float a, float b, int c, int d);
extern void FUN_003231a0(float a, float b, int c, int d);
extern TaskRec *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_0017ec90(void), FUN_00161570(void), FUN_00161ab0(void), FUN_0031ff90(void);
extern void FUN_00161680(void), FUN_001618e0(void), FUN_0017f2d0(void), FUN_0014a930(void);
extern void FUN_00161bb0(void), FUN_001940f0(void), FUN_00183c40(void);
extern void FUN_00184cc0(void), FUN_00184da0(void), FUN_001860f0(void), FUN_00141cf0(void);
extern void FUN_0016a8b0(unsigned char, int);
extern int  versus_clampedDiff(int a);
extern void FUN_0012f7f0(void);
extern int  FUN_00161ed0(TaskRec *t, int id);
extern void FUN_0017d790(void *p, int side);
extern void FUN_00189cd0(int id, int c, ActorI *a);
extern void FUN_00160fe0(ActorI *a, short b, int c);
extern float FUN_0012f9c0(unsigned a, unsigned char b);
extern short FUN_0018e2e0(unsigned short a);
extern void FUN_00189aa0(int id, int c, ActorI *a, unsigned char side, unsigned char m);
extern void *charRes_get(int);
extern void FUN_00305010(void *, void *, void *);
extern void FUN_001631a0(TaskRec *t);
extern void FUN_0018b7c0(int side);
extern void FUN_0033a790(void);
extern void practice_applyGaugeMode(void);
extern void FUN_0033a950(void);
extern void FUN_0030f970(int);

void FUN_0030da70(int arg)
{
    Side *s;
    int i, j;
    int sel;
    int n, r;
    int base, id;
    TaskRec *t;
    ActorI *a;
    int c;

    g_1dc0398 = 0;
    sel = 0;
    task_initPool();
    slots_releaseAll();
    g_9bda00 = 0;
    FUN_00150cc0();
    cam_resetScroll();
    g_9bda50 = 3;
    g_9bda60 = 99;
    g_9bda66 = 0;
    g_9bda68 = 0;
    if (g_gameMode == 8)
        g_1dde8d0 = 0;

    if (g_settings.opt0 == 1) {
        switch (g_gameOpts.o2) {
        case 0: g_9bda64 = 126; g_9bda62 = 126; break;
        case 1: g_9bda64 = 108; g_9bda62 = 108; break;
        default:
        case 2: g_9bda64 = 90; g_9bda62 = 90; break;
        case 3: g_9bda64 = 72; g_9bda62 = 72; break;
        case 4: g_9bda64 = 54; g_9bda62 = 54; break;
        case 5: g_9bda64 = -1; g_9bda62 = -1; break;
        }
    } else {
        switch (g_gameOpts.o2) {
        case 0: g_9bda64 = 134; g_9bda62 = 134; break;
        case 1: g_9bda64 = 126; g_9bda62 = 126; break;
        default:
        case 2: g_9bda64 = 108; g_9bda62 = 108; break;
        case 3: g_9bda64 = 90; g_9bda62 = 90; break;
        case 4: g_9bda64 = 72; g_9bda62 = 72; break;
        case 5: g_9bda64 = -1; g_9bda62 = -1; break;
        }
    }

    switch (g_gameMode) {
    case 8:
    case 14:
    case 6:
        g_9bda64 = -1; g_9bda62 = -1;
        break;
    case 7:
        if (g_challenge.h3a == -1) {
            g_9bda60 = 99;
            g_9bda64 = -1; g_9bda62 = -1;
        } else {
            g_9bda60 = g_challenge.h3a;
            g_9bda64 = 90; g_9bda62 = 90;
        }
        break;
    case 13:
        if (g_settings.opt0 == 1) {
            g_9bda64 = 90; g_9bda62 = 90;
        } else {
            g_9bda64 = 108; g_9bda62 = 108;
        }
        break;
    }

    if (g_settings.opt3 == 0 && g_gameMode != 7 && g_sides[0].b05 != g_sides[1].b05) {
        g_9bda64 = -1; g_9bda62 = -1;
    }
    if (g_sceneId == 0x102) {
        g_9bda64 = 90; g_9bda62 = 90;
    }
    FUN_001738a0();
    FUN_00152290();
    FUN_0017e850();
    FUN_0017dba0();
    FUN_0015c2f0();
    g_9ba1f8 = 0;
    FUN_0012e930();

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
    FUN_00322b60();
    fillFloatRamp(3.0f, 0.01f, 1, 5);
    FUN_003231a0(15.0f, 0.01f, 6, 100);
    fillFloatRamp(2.6f, 0.0001f, 256, 300);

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
            r = n + g_3c0730[g_gameOpts.o1][g_9bd9f8];
            if (r < 0)
                r = 0;
            if (r >= 8)
                r = 7;
            g_415c50 = r;
        }
    }

    g_9bd9b8 = 0;
    g_9bcec0 = 0;
    g_9b4510 = 0;
    g_9b4508 = 0;
    task_create(FUN_0017ec90, s_403628, 36, 0, 0);
    task_create(FUN_00161570, s_403628, 36, 0, 0);
    task_create(FUN_00161ab0, s_403628, 36, 0, 0);
    task_create(FUN_0031ff90, s_403628, 36, 0, 0);
    task_create(FUN_00161680, s_403628, 36, 0, 0);
    task_create(FUN_001618e0, s_403628, 36, 0, 0);
    task_create(FUN_0017f2d0, s_403628, 36, 0, 0);
    task_create(FUN_0014a930, s_403628, 38, 0, 0);
    task_create(FUN_00161bb0, s_403628, 56, 0, 0);
    task_create(FUN_001940f0, s_403628, 56, 0, 0);
    task_create(FUN_00183c40, s_403628, 18, 0, 0);
    FUN_0016a8b0(1, arg);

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
                s->member[j].s08 = (short)g_challenge.perSide[i];
            s->member[j].s0a = s->member[j].s08;
            s->member[j].s0c = 112;
            s->member[j].s0e = 112;
        }
    }
    FUN_0012f7f0();

    for (i = 0; i < 2; i++) {
        s = &g_sides[i];
        t = task_create(FUN_00184cc0, s_403628, i + 2, 2, 0);
        *(short *)t->p = i;
        t = task_create(FUN_00184da0, s_403630, i + 6, 1, 0);
        base = (i & 3) | ((i << 2) & 0xc);
        *(unsigned char *)t->p = base | 0x100;
        s->w64[1] = (int)task_create((void *)g_363c40[0], s_403628, i + 10, 36, 0);
        for (j = 0; j < s->b05; j++) {
            if (g_gameMode == 13)
                id = ((j << 4) & 0x30) | base | 0x100;
            else if (s->b0a == 1)
                id = ((j << 4) & 0x30) | base | 0x100;
            else
                id = ((j << 4) & 0x30) | base | 0x200;
            (&s->w64[2])[j] = (int)task_create(FUN_001860f0, s_403628, i + 14, 0x60c, 0);
            s->memberPtr[j] = (int *)task_create(FUN_00141cf0, s_403628, i + 19, 0x60c, 0);
            s->objTbl[j] = (int *)FUN_00161ed0((TaskRec *)s->memberPtr[j], id);
        }
        s->w64[0] = (int)s->memberPtr[s->b03];
    }

    for (i = 0; i < 2; i++) {
        s = &g_sides[i];
        if (g_gameMode == 13) {
            r = versus_clampedDiff(i);
            if (r < -1)
                s->i3c = 224;
            if (r < -3)
                s->i38 = 336;
        }
        FUN_0017d790(((TaskRec *)s->w64[1])->p, i);
        for (j = 0; j < s->b05; j++) {
            if (g_gameMode == 13)
                id = ((j << 4) & 0x30) | ((i & 3) | ((i << 2) & 0xc)) | 0x100;
            else if (s->b0a == 1)
                id = ((j << 4) & 0x30) | ((i & 3) | ((i << 2) & 0xc)) | 0x100;
            else
                id = ((j << 4) & 0x30) | ((i & 3) | ((i << 2) & 0xc)) | 0x200;
            a = (ActorI *)((TaskRec *)(&s->w64[2])[j])->p;
            c = s->member[j].m01;
            a->id = id;
            a->hea = c;
            a->hec = 0;
            a->state = 0;
            a->flags490 = 0;
            a->flags494 = 0;
            a->flags498 = 0;
            a->flags49c = 0;
            t = (TaskRec *)s->memberPtr[j];
            a = (ActorI *)t->p;
            FUN_00189cd0(id, c, a);
            FUN_00160fe0(a, *(short *)&((int (*)[3])g_363e60)[i][j], 672);
            a->b08 = 0;
            a->f04 = FUN_0012f9c0(a->id, a->b08);
            a->f90 = 2.0f;
            a->f94 = 2.0f;
            a->flags49c |= 0x100;
            a->b4a4 = FUN_0018e2e0(a->hea) >> 8;
            FUN_00189aa0(id, c, a, i, j);
            a->b8c = 60;
            if (i == 0)
                a->b8c |= 2;
            FUN_00305010(a->a9c, s_3636e8, charRes_get(s->member[j].m01));
            FUN_001631a0(t);
        }
        ((ActorI *)((TaskRec *)s->w64[0])->p)->b8c &= 3;
        FUN_0018b7c0(i);
    }

    if (g_gameMode == 8) {
        FUN_0033a790();
        practice_applyGaugeMode();
        FUN_0033a950();
        g_9bdad8 = 0;
    }
    if (g_gameMode == 4 || g_gameMode == 5)
        FUN_0014b030();
    scene_change(FUN_0030f970, arg);
}
