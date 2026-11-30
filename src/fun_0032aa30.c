#include "symbols.h"

typedef struct T32aa30 {
    short x, y;
    float f4;
    char pad6[0x44];
    float f4c, f50;
    char pad54[0x1c];
    int i70, i74;
    unsigned char b78, b79;
    char pad7a[2];
    float f7c, f80;
    short s84, s86;
    unsigned short s88;
    char pad8a[0x1a2];
    int i22c, i230;
} T32aa30;

extern char s_404580[];
extern void obj_paramClear(T32aa30 *);
extern void obj_animInit(void *);
extern void obj_clearPartState(void *);
extern void obj_initPartQuad(void *);

/* obj_createScriptTask 0x32AA30, 464 bytes */
/* desc: Creates a child scripted object task at an offset from its parent, running a given script. */
int obj_createScriptTask(unsigned short a, unsigned short b, unsigned short mode, short dx, short dy, int srcp)
{
    Task *src = (Task *)srcp;
    Task *o = task_create(obj_scriptTask, s_404580, 0x27, 0x2c8, srcp);
    T32aa30 *t;
    T32aa30 *s;
    if (o) {
    t = o->work;
    s = src->work;
    obj_paramClear(t);
    obj_animInit((char *)t + 0x124);
    obj_scriptInitState(t);
    obj_clearPartState((char *)t + 0x13c);
    obj_initPartQuad((char *)t + 0x8c);
    t->b79 = s->b79;
    t->x = s->x + dx;
    t->y = s->y + dy;
    t->i70 = s->i70;
    t->i74 = s->i74;
    t->i22c = dx;
    t->i230 = dy;
    t->s84 = 0;
    t->s86 = a;
    t->s88 = 0xffff;
    t->b78 = s->b78;
    t->f7c = 1.0f;
    t->f80 = 1.0f;
    t->f4c = 1.0f;
    t->f50 = 1.0f;
    switch (mode) {
    case 0: t->f4 = 0.001f + s->f4; break;
    case 1: t->f4 = s->f4 - 0.001f; break;
    case 2: t->f4 = 0.001f + s->f4; break;
    case 3: t->f4 = s->f4 - 0.001f; break;
    }
    return 1;
    }
    return 0;
}
