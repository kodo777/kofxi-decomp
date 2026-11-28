#pragma readonly_strings on   /* string literals in .rodata, as in the original build (docs/FILE-SPLITS.md) */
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
extern void FUN_0032ca40(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0019f590(void *p, int v, int n);
void FUN_00198140(int a0, int *out, int a2);
void FUN_00198200(int a0, int *out, int a2);

/* FUN_00198140 0x198140, 192 bytes */
void FUN_00198140(int a0, int *out, int a2)
{
    Task *t = task_create(FUN_0032ca40, "LoadFile", 63, 60, 0);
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
/* FUN_00198200 0x198200, 192 bytes */
void FUN_00198200(int a0, int *out, int a2)
{
    Task *t = task_create(FUN_0032ca40, "LoadFile", 63, 60, 0);
    TD *d;
    if (t == 0) {
        *out = -3;
        return;
    }
    d = t->data;
    d->a = 0;
    d->e = 1;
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
