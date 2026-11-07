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
    char   pad[16];
    TData *data;
} Task;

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
extern void FUN_00176760(void);
extern void FUN_0019f590(void *p, int v, int n);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
#define g_tasks ((Task **)g_9ba240)

/* FUN_0017a8f0 0x17A8F0, 208 bytes */
Hdr *FUN_0017a8f0(Hdr *h, Src *s)
{
    Task  *t = task_create(FUN_00176760, s_3de6d8, h->id, 216, 0);
    TData *d;
    int   *p;
    FUN_0019f590(t->data, 0, 216);
    g_tasks[h->id] = t;
    d = t->data;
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
