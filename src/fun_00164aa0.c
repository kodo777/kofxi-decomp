#include "symbols.h"

typedef struct S164aa0 { char pad[0xdc]; unsigned dc; char pad2[0x5dc - 0xe0]; void *f5dc; char pad3[0x5ec - 0x5e0]; short f5ec; short f5ee; } S164aa0;
typedef struct O164aa0 { char pad[0x10]; S164aa0 *p; } O164aa0;
typedef struct C164aa0 { char pad[0xdc]; unsigned dc; } C164aa0;

extern char s_3dd450[];
extern O164aa0 *task_create(void *fn, char *name, int a, int b, void *c);
extern void FUN_001641b0(O164aa0 *, C164aa0 *, int);
extern void FUN_00164740(S164aa0 *, C164aa0 *);

/* FUN_00164aa0 0x164AA0, 224 bytes */
O164aa0 *FUN_00164aa0(void *a0, int a1, void *a2, short a3, short a4, C164aa0 *a5)
{
    O164aa0 *t;
    S164aa0 *s;
    unsigned char k;
    k = a5 ? (unsigned char)((a5->dc & 0xc) >> 2) : 0;
    t = task_create(a2, s_3dd450, (unsigned char)k + 45, 0x60c, a0);
    if (!t) return 0;
    s = t->p;
    s->f5dc = t;
    FUN_001641b0(t, a5, a1);
    if (a5) {
        s->f5ec = a3;
        s->f5ee = a4;
        FUN_00164740(s, a5);
    }
    return t;
}
