#include "symbols.h"
extern float FUN_00150ba0(int, int);
extern short FUN_00153370(int);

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

extern char s_3dd0b0[];
extern void obj_paramClear(T151820 *);
extern void obj_animInit(void *);
extern void obj_clearPartState(void *);
extern void stage_getObjectRecord(ObjRec *, int);
extern void stage_calcParallaxPos(int idx, unsigned char *p, short *b, short *out);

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
            t = task_create(obj_scriptTask, s_3dd0b0, 0x27, 0x2c8, (int)arg)->work;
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
