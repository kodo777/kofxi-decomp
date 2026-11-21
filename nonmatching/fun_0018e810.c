/* NON-MATCHING best attempt: best 94.6%: s-regs differ (target s0=slot/p s1=off s2=s/id s3=r s4=a) and target recomputes lui/addiu g_charRes+0x78; addu s0,v1,s1 in the heap_allocFirstFit64 else-branch, which CW CSEs away for a separate q = (char*)&g_charRes[0].f78+off or a reshaped tree (both 94.6%). q = &g_charRes[s].f78 keeps a recompute (93.6%, s*0x98 redone in full, not via off) and gives s2=s s3=r like the target, but s1/s0 swap (slot s1, off s0, id s1); next try: whole function in g_charRes[s] form with r as &g_charRes[s] only where needed, or s as int; all-g_charRes[s] folds p to r+0x78 (worse) */
#include "symbols.h"
#include "charres.h"

extern int g_9bd430[];
extern int FUN_0018e7a0(void);
extern void FUN_0032d010(void *a, int n);
extern int FUN_0032c8b0(int, int);
extern int FUN_0032d2a0(int id);
extern int FUN_001a4e80(int key);
extern void FUN_0032d300(int a);
extern signed char FUN_00198080(int a, int b);
extern void FUN_00198200(void *buf, int *tbl, int *out);
extern void FUN_0018ec60(int a, int b);

#define ST(r) (*(unsigned char *)&(r)->f94)

/* FUN_0018e810 0x18E810, 592 bytes */
int FUN_0018e810(int a)
{
    char buf[64];
    unsigned char *slot;
    int off;
    unsigned char s;
    CharRes *r;
    int *p;
    unsigned short id;
    int v;

    s = FUN_0018e7a0();
    slot = &g_charSlot[(unsigned short)a];
    if (*slot == 0xFF) {
        g_9bbc40[(unsigned short)a] = s;
        off = s * 0x98;
        r = (CharRes *)((char *)g_charRes + off);
        switch (ST(r)) {
        case 0:
            if (FUN_00198080(0, 0) != -1) {
                return 0;
            }
            id = a;
            p = (int *)((char *)&g_charRes[0].f78 + off);
            *p = 0;
            FUN_0032d010(buf, id);
            if (id == 48) {
                *p = FUN_0032c8b0(5, 12);
                ST(r) = 2;
            } else if (id == 49) {
                *p = FUN_0032c8b0(5, 13);
                ST(r) = 2;
            } else if (id == 40) {
                *p = FUN_0032c8b0(5, 11);
                ST(r) = 2;
            } else {
                v = FUN_0032d2a0(id);
                if (v != 0) {
                    *p = FUN_001a4e80(v);
                    FUN_0032d300(id);
                    ST(r) = 2;
                } else {
                    int *q = &g_charRes[s].f78;
                    *q = heap_allocFirstFit64(0x183800);
                    FUN_00198200(buf, g_9bd430, q);
                    ST(r) = ST(r) + 1;
                }
            }
            break;
        case 1:
            if (FUN_00198080(0, 0) != -2) {
                FUN_00197ff0();
                ST(r) = ST(r) + 1;
            }
            break;
        case 2:
            FUN_0018ec60(a, s);
            *slot = s;
            g_charResCount++;
            FUN_00197ff0();
            return 1;
        }
        return 0;
    }
    return 1;
}
