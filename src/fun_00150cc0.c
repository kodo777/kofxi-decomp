#include "symbols.h"
#include "camera.h"
#include "stage.h"
typedef struct { unsigned short id; short x, y; unsigned short v6, v8, va; unsigned char bc, bd, be, bf, b10, b11; } PanelRec;
typedef struct { unsigned char f; short x, y; } Pt;
typedef struct { unsigned short a, b; int c[4]; } Q;
typedef struct Obj1516 {
    short id;
    unsigned char pad2;
    unsigned char b3;
    float f4;
    float f8;
    char pad[0x98];
    short a4;
    short a6;
} Obj1516;
typedef struct ObjRec {
    unsigned short id;
    short x, y;
    unsigned short s6, s8, sa;
    unsigned char flags, bd, be;
} ObjRec;
typedef struct P78 { unsigned char f; char pad; short x, y; } P78;
typedef struct P70 { unsigned char f; char pad; short x, y; } P70;
typedef struct T151820 {
    short x, y;
    float f4;
    char pad8[0x44];
    float f4c, f50;
    char pad54[0x1c];
    int i70, i74;
    unsigned char b78, b79;
    char pad7a[2];
    float f7c, f80;
    unsigned short s84;
    short s86;
    unsigned short s88;
    char pad8a[6];
    char *p90;
    char pad94[0x70];
    int i104, i108;
    char pad10c[6];
    short s112, s114;
    char b116;
    char pad117[0x1ad];
    unsigned char b2c4;
} T151820;
extern void FUN_00152e00(void);
extern void FUN_00153930(void);
extern void stage_WeatherParticleInit(int);
extern float FUN_00150ba0(int, int);
extern void stage_getPanelRecord(PanelRec *r, int idx);
extern void stage_getColorPanelRecord(void *out, unsigned short a);
extern void stage_getPartRecord(void *out, unsigned short a);
extern void stage_getTextureSize(void *out, short a);
extern void stage_drawPanelQuad(short *a, void *b, unsigned char c, int d, float f1, float f2);
extern short FUN_00153370(int);
extern void obj_paramClear(T151820 *);
extern void obj_animInit(void *);
extern void obj_clearPartState(void *);
extern void stage_getObjectRecord(ObjRec *, int);
void stage_createTasks(void);
void stage_setQuadUvs(float *p, float a, float b, float c, float d, float e, float f);
void stage_setQuadColors(int *p, int a, int b, int c, int d, unsigned int e);
void stage_calcParallaxPos(int idx, unsigned char *p, short *b, short *out);
void stage_createPanelTasks(Task *arg);
void stage_PanelTask(void *arg0);
void stage_createObjectTasks(void *arg);

/* stage_createTasks 0x150CC0, 432 bytes */
/* desc: stage setup: camera home, fade colors, background tasks including "Snow" and "LensFlare" */
void stage_createTasks(void)
{
    Task *t;
    g_92f348 = 0;
    if (g_stageId < 9) {
        g_9bda20 = 0;
        FUN_00152b10();
        stage_loadShadowParams();
        g_cam.homeX = g_stage.rangeX - 320;
        g_cam.homeY = g_stage.rangeY - 240;
        stage_applyFadeColors();
        FUN_00152e00();
        t = task_create(stage_updateEffects, "", 39, 4, 0);
        stage_createPanelTasks(t);
        stage_createObjectTasks(t);
        if (g_stageId == 3) {
            t = task_create(stage_WeatherParticleTask, "Snow", 39, 2008, 0);
            if (t) stage_WeatherParticleInit((int)t->work);
        }
        if (g_stageId == 4) {
            task_create(FUN_00153930, "LensFlare", 39, 0, 0);
        }
    } else {
        g_9bda20 = 1;
        FUN_00152b10();
        stage_loadShadowParams();
        g_cam.homeX = g_stage.rangeX - 320;
        g_cam.homeY = g_stage.rangeY - 240;
        task_create(stage_updateEffects, "", 39, 4, 0);
        task_create(stage_ModelDrawTask, " \0\0\0", 39, 0, 0); /* " " at 8 alignment: CW aligns a string of <= 4 bytes to 4, 5+ to 8 */
    }
}
/* stage_setQuadUvs 0x150E70, 112 bytes */
/* desc: Computes texture coordinates from a source rectangle and texture size and writes them to a four-vertex quad. */
void stage_setQuadUvs(float *p, float a, float b, float c, float d, float e, float f)
{
    float u0 = a / e;
    float u1 = u0 + c / e;
    float v0 = b / f;
    float v1 = v0 + d / f;

    p[3] = u0;
    p[4] = v0;
    ((int *)p)[5] = -1;
    ((int *)p)[6] = 0;
    p[10] = u0;
    p[11] = v1;
    ((int *)p)[12] = -1;
    ((int *)p)[13] = 0;
    p[17] = u1;
    p[18] = v0;
    ((int *)p)[19] = -1;
    ((int *)p)[20] = 0;
    p[24] = u1;
    p[25] = v1;
    ((int *)p)[26] = -1;
    ((int *)p)[27] = 0;
}
/* stage_setQuadColors 0x150EE0, 64 bytes */
/* desc: Writes four corner colours with a shared alpha into a four-vertex quad. */
void stage_setQuadColors(int *p, int a, int b, int c, int d, unsigned int e)
{
    unsigned int hi = (e & 0xff) << 24;
    p[5] = a | hi;
    p[6] = 0;
    p[12] = b | hi;
    p[13] = 0;
    p[19] = c | hi;
    p[20] = 0;
    p[26] = d | hi;
    p[27] = 0;
}
/* desc: Computes an object's position from its base coordinates, anchor flags and the layer's parallax factors. */
void stage_calcParallaxPos(int idx, unsigned char *p, short *b, short *out) {
    short dx, dy, x, y;
    unsigned char f;
    dx = (short)(g_stage.rangeX - g_stage.rangeX * g_92f130[idx][0]);
    dy = (short)(g_stage.rangeY - g_stage.rangeY * g_92f134[idx][0]);
    f = p[0];
    if (f & 8) {
        x = *(short *)(p + 2) - dx;
    } else if (f & 4) {
        x = *(short *)(p + 2) + dx;
    } else {
        x = *(short *)(p + 2);
    }
    if (f & 1) {
        y = *(short *)(p + 4) - dy;
    } else if (f & 2) {
        y = *(short *)(p + 4) + dy;
    } else {
        y = *(short *)(p + 4);
    }
    out[0] = x + b[1];
    out[1] = y + b[2];
}
/* stage_createPanelTasks 0x151110, 1472 bytes */
/* desc: creates the "STAGE COLOR" and "STAGE PANEL" tasks from the stage records */
void stage_createPanelTasks(Task *arg)
{
    int i;
    unsigned char n;
    PanelRec r;
    Task *t;
    char *s1;
    char *s0;

    n = stage_getPanelCount();
    for (i = 0; i < n; i++) {
        stage_getPanelRecord(&r, i);
        if (r.bf & 0x20)
            continue;
        if (r.bf & 1)
            t = task_create(stage_PanelTask, "STAGE COLOR", 0x27, 0xf0, (int)arg);
        else
            t = task_create(stage_PanelTask, "STAGE PANEL", 0x27, 0xf0, (int)arg);
        if (t) {
            Pt a, b;
            PanelRec r2;
            Q q;
            s1 = t->work;
            *(unsigned char *)(s1 + 3) = r.id;
            *(short *)s1 = r.v6;
            if (((unsigned char *)g_92f130[*(unsigned char *)(s1 + 3)])[22])
                *(float *)(s1 + 0xa8) = 11.8f - FUN_00150ba0(*(unsigned char *)(s1 + 3), 0);
            else
                *(float *)(s1 + 0xa8) = 2.6f - FUN_00150ba0(*(unsigned char *)(s1 + 3), 0);
            *(float *)(s1 + 4) = r.v8 / 100;
            *(float *)(s1 + 8) = r.va / 100;
            *(unsigned char *)(s1 + 2) = 0;
            *(char **)(s1 + 0x10) = s_35e7b8;
            *(int *)(s1 + 0x84) = 0;
            s0 = s1 + 12;
            switch ((r.bf & 0xc) >> 2) {
            case 0:
                *(int *)(s0 + 0x78) = 0;
                break;
            case 1:
                *(int *)(s0 + 0x78) = 0;
                break;
            case 2:
                *(int *)(s0 + 0x78) = 0x2000;
                break;
            case 3:
                *(int *)(s0 + 0x78) = 0;
                break;
            }
            *(short *)(s0 + 0x86) = 0;
            *(short *)(s0 + 0x86) = 0;
            if (r.be & 0x80)
                *(int *)(s0 + 0x7c) = 1;
            else
                *(int *)(s0 + 0x7c) = 0;
            *(unsigned char *)(s0 + 0x8a) = r.b10 & 3;
            if (r.bf & 2) {
                stage_getPanelRecord(&r2, r.b11);
                a.f = r2.bc;
                a.x = r2.x;
                a.y = r2.y;
                b.f = r.bc;
                b.x = r.x;
                b.y = r.y;
                stage_calcParallaxPos(r2.id, (unsigned char *)&a, (short *)&b, (short *)(s1 + 0xa4));
            } else {
                b.f = 0;
                b.x = 0;
                b.y = 0;
                a.f = r.bc;
                a.x = r.x;
                a.y = r.y;
                stage_calcParallaxPos(*(unsigned char *)(s1 + 3), (unsigned char *)&a, (short *)&b, (short *)(s1 + 0xa4));
            }
            if (r.bf & 1) {
                stage_getColorPanelRecord(&q, r.v6);
                *(unsigned short *)(s0 + 0x82) = q.a;
                *(unsigned short *)(s0 + 0x84) = q.b;
                *(unsigned char *)(s0 + 0x8b) = 1;
                *(short *)(s0 + 0x80) = 0;
                stage_setQuadUvs((float *)(s0 + 8), 0.0f, 0.0f, (float)(unsigned int)q.a, (float)(unsigned int)q.b,
                             (float)(unsigned int)q.a, (float)(unsigned int)q.b);
                stage_setQuadColors((int *)(s0 + 8), q.c[0], q.c[1], q.c[2], q.c[3], r.bd);
            } else {
                struct { short a0; unsigned short v[4]; } u;
                unsigned short w[2];
                stage_getPartRecord(&u, r.v6);
                stage_getTextureSize(w, u.a0);
                *(unsigned short *)(s0 + 0x82) = u.v[2];
                *(unsigned short *)(s0 + 0x84) = u.v[3];
                *(unsigned char *)(s0 + 0x8b) = 0;
                *(short *)(s0 + 0x80) = u.a0;
                stage_setQuadUvs((float *)(s0 + 8), (float)(unsigned int)u.v[0], (float)(unsigned int)u.v[1], (float)(unsigned int)u.v[2],
                             (float)(unsigned int)u.v[3], (float)(unsigned int)w[0], (float)(unsigned int)w[1]);
                stage_setQuadColors((int *)(s0 + 8), 0xffffff, 0xffffff, 0xffffff, 0xffffff, r.bd);
            }
        }
    }
}
/* desc: Task created as STAGE PANEL or STAGE COLOR that applies per-stage fixups and draws its panel each frame. */
void stage_PanelTask(void *arg0) {
    Obj1516 *o;
    if (!(g_92f348 & 2)) {
        o = *(Obj1516 **)((char *)arg0 + 0x10);
        if (g_stageId == 7) {
            if (o->id == 0x35) {
                o->a4 = 0x41;
                o->a6 = 0x1B1;
            }
            if (o->id == 0x41 && o->a4 == 0x600) o->a4 = 0x5FF;
            if (o->id == 0x42 && o->a4 == 0x400) o->a4 = 0x3FF;
        } else if (g_stageId == 8) {
            if (o->id == 3 && o->a4 == 0x400) o->a4 = 0x3FF;
            if (o->id == 4 && o->a4 == 0x400) o->a4 = 0x3FF;
            if (o->id == 6 && o->a4 == 0x400) o->a4 = 0x3FF;
        }
        stage_drawPanelQuad(&o->a4, (char *)o + 0xC, o->b3, 0, o->f4, o->f8);
    }
}
/* stage_createObjectTasks 0x151820, 592 bytes */
/* desc: creates one stage object task per record in stage data chunk 11 */
void stage_createObjectTasks(void *arg)
{
    int n = (unsigned char)stage_getObjectCount();
    ObjRec r, q;
    P78 a;
    P70 b;
    T151820 *t;
    unsigned short i;
    for (i = 0; i < n; i++) {
        stage_getObjectRecord(&r, i);
        if (!(r.flags & 2)) {
            t = task_create(obj_scriptTask, "", 0x27, 0x2c8, (int)arg)->work;
            t->b79 = r.id;
            obj_animInit((char *)t + 0x124);
            obj_paramClear(t);
            t->b2c4 = r.be;
            if (r.flags & 1) {
                stage_getObjectRecord(&q, r.sa);
                a.f = q.bd;
                a.x = q.x;
                a.y = q.y;
                b.f = r.bd;
                b.x = r.x;
                b.y = r.y;
                stage_calcParallaxPos(q.id, (unsigned char *)&a, (short *)&b, (short *)t);
            } else {
                b.f = 0;
                b.x = 0;
                b.y = 0;
                a.f = r.bd;
                a.x = r.x;
                a.y = r.y;
                stage_calcParallaxPos(t->b79, (unsigned char *)&a, (short *)&b, (short *)t);
            }
            t->i70 = 0;
            t->i74 = 0;
            t->s84 = r.s6;
            t->s86 = FUN_00153370(t->s84);
            t->s88 = 0xffff;
            obj_scriptInitState(t);
            obj_clearPartState((char *)t + 0x13c);
            if (*((unsigned char *)&g_92f130[t->b79][0] + 22)) {
                t->f4 = 11.8f - FUN_00150ba0(t->b79, 1);
            } else {
                t->f4 = 2.6f - FUN_00150ba0(t->b79, 1);
            }
            t->b78 = r.s8;
            t->f7c = 1.0f;
            t->f80 = 1.0f;
            t->f4c = 1.0f;
            t->f50 = 1.0f;
            t->i104 = 0;
            t->p90 = s_35e7b8;
            t->i108 = 1;
            t->b116 = 0;
            t->s112 = 0;
            t->s114 = 0;
        }
    }
}
