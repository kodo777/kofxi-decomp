#include "symbols.h"

typedef struct S3238b {
    int f0; int f4; int f8; short fC; short fE;
    unsigned short f10; unsigned short f12; short f14; short f16; short f18; short f1A; short f1C;
} S3238b;

extern int **director_getSpriteSlot(int a, int b);
extern int director_getScriptData(int a, int b, int c);
extern void director_setCtrlTask(int a, void *b, int c);
extern char s_403ed8[];

/* director_createCtrlTask 0x323890, 240 bytes */
/* desc: Creates the "Director Ctrl" script task for a script id if that script exists. */
char *director_createCtrlTask(int a, int b, int c)
{
    Task *t = 0;
    if (*director_getSpriteSlot(a, c) != 0) {
        t = task_create(director_ctrlTask, s_403ed8, 0x40, 0x20, 0);
        if (t != 0) {
            S3238b *p = t->work;
            int v;
            p->f12 = a;
            p->f10 = 0;
            v = director_getScriptData(p->f12, p->f10, c);
            p->f4 = v;
            p->f8 = v;
            p->fC = 0;
            p->fE = 0;
            p->f18 = b;
            p->f1A = 0;
            p->f14 = c;
            p->f16 = director_getBankSpriteBase(c);
            p->f1C = -1;
            director_setCtrlTask(a, t, c);
        }
    }
    return (char *)t;
}
