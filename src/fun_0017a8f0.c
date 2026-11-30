#include "symbols.h"

typedef struct {
    int  *self;
    int  *p4;
    int   p8;
    char *pc;
    int   pad10;
    int   p14;
} TData;


typedef struct {
    int   v0;
    char  pad[12];
    int  *p10;
} Src;

typedef struct {
    short s0;
    short id;
} Hdr;

extern char s_3de6d8[];
#define g_tasks ((Task **)g_9ba240)

/* result_cmdCreateObjTask 0x17A8F0, 208 bytes */
/* desc: Script command that creates a DEMO_N_TASK object task with its own script data. */
Hdr *result_cmdCreateObjTask(Hdr *h, Src *s)
{
    Task  *t = task_create(result_objTask, s_3de6d8, h->id, 216, 0);
    TData *d;
    int   *p;
    mem_setBytes(t->work, 0, 216);
    g_tasks[h->id] = t;
    d = t->work;
    d->self = (int *)t;
    d->p14 = s->v0;
    p = s->p10;
    d->p4 = p;
    d->pc = (char *)p + 256;
    d->pc = d->pc + p[h->id] * 2;
    d->pc = d->pc + 256;
    d->p8 = (int)d->pc;
    return (Hdr *)((char *)h + 4);
}
