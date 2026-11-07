#include "symbols.h"

typedef struct {
    int  a;
    char name[0x20];
    int  b;
    int  c;
    char e;
} TD;

typedef struct {
    char pad[16];
    TD  *data;
} Task;

extern char s_3de920[];
extern void FUN_0032cdd0(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0019f590(void *p, int v, int n);

/* FUN_001982c0 0x1982C0, 192 bytes */
void FUN_001982c0(int a0, int *out, int a2)
{
    Task *t = task_create(FUN_0032cdd0, s_3de920, 63, 76, 0);
    TD *d;
    if (t == 0) {
        *out = -3;
        return;
    }
    d = t->data;
    d->a = 0;
    d->e = 0;
    FUN_0019f590(d->name, 0, 32);
    FUN_00129f70(d->name, a0);
    d->b = a2;
    if (out != 0) {
        d->c = (int)out;
        *out = -2;
        return;
    }
    d->c = 0;
}
