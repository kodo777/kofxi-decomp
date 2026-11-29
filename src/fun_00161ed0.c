#include "symbols.h"
extern void FUN_00162070(void);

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


extern char s_3dd410[];

/* aft_createCtrlTask 0x161ED0, 112 bytes */
/* desc: creates the task named AFT CTRL and initialises its work */
void aft_createCtrlTask(int unused, int val)
{
    TaskData *d = task_create(FUN_00162070, s_3dd410, 53, 912, unused)->work;
    d->a = val;
    d->b = 0;
    d->c = 0;
    d->d = 0;
    d->e = 0;
    d->f = 0;
    d->g = 1;
    d->h = 0;
}
