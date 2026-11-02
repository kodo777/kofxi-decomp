#include "symbols.h"

typedef struct {
    int   a;
    short b;
    short c;
    short d;
    short e;
    short f;
    short g;
    char  h;
} TaskData;

typedef struct {
    char      pad[16];
    TaskData *data;
} Task;

extern char s_3dd410[];
extern void FUN_00162070(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_00161ed0 0x161ED0, 112 bytes */
void FUN_00161ed0(int unused, int val)
{
    TaskData *d = task_create(FUN_00162070, s_3dd410, 53, 912, unused)->data;
    d->a = val;
    d->b = 0;
    d->c = 0;
    d->d = 0;
    d->e = 0;
    d->f = 0;
    d->g = 1;
    d->h = 0;
}
