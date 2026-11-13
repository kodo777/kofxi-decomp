/* NON-MATCHING best attempt: best 94.6%: structure matches (switch cases 0,1,2, break to shared return 0, if-wrapped early return 1); only s-register allocation differs (target s0=slot s1=off s2=s s3=CharRes* s4=a, ours s2=slot s3=s s0=r), p/slot reuse of s0 in case 0 not reproduced; also 16 bytes short */
#include "symbols.h"
#include "charres.h"

extern int g_9bbdc8;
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
    unsigned short id;
    int v;
#define p ((int *)slot)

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
            slot = (unsigned char *)((char *)&g_9bbdc8 + off);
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
                    slot = (unsigned char *)((char *)&g_9bbdc8 + off);
                    *p = heap_allocFirstFit64(0x183800);
                    FUN_00198200(buf, g_9bd430, p);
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
