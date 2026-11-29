#include "symbols.h"

typedef struct S164aa0 { char pad[0xdc]; unsigned dc; char pad2[0x5dc - 0xe0]; void *f5dc; char pad3[0x5ec - 0x5e0]; short f5ec; short f5ee; } S164aa0;
typedef struct C164aa0 { char pad[0xdc]; unsigned dc; } C164aa0;

extern char s_3dd450[];
extern void bullet_initWork(Task *, C164aa0 *, int);
extern void bullet_placeAtOwner(S164aa0 *, C164aa0 *);

/* fx_createEffectTask 0x164AA0, 224 bytes */
/* desc: creates the EFFECT task and initialises it from the owner */
Task *fx_createEffectTask(void *a0, int a1, void *a2, short a3, short a4, C164aa0 *a5)
{
    Task *t;
    S164aa0 *s;
    unsigned char k;
    k = a5 ? (unsigned char)((a5->dc & 0xc) >> 2) : 0;
    t = task_create(a2, s_3dd450, (unsigned char)k + 45, 0x60c, (int)a0);
    if (!t) return 0;
    s = t->work;
    s->f5dc = t;
    bullet_initWork(t, a5, a1);
    if (a5) {
        s->f5ec = a3;
        s->f5ee = a4;
        bullet_placeAtOwner(s, a5);
    }
    return t;
}
