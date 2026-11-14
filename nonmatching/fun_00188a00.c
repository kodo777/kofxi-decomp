/* NON-MATCHING best attempt: best 99.9%: only s(s3)/b(s1) register swap differs (s=0 gets s1, b gets s3). Tried local decl order, a/b swap, s at fn top vs in block, hoisting s init (worse), (signed char) cast on callee int return fixes dsll32 */
#include "symbols.h"

typedef struct HitObj {
    unsigned char pad[0x8C]; unsigned char f8c;
    unsigned char pad1[0xDC - 0x8D]; int id;
    unsigned char pad2[0x264 - 0xE0]; unsigned char cnt;
    unsigned char pad3[0x48C - 0x265]; unsigned int f48c;
    unsigned int f490;
    unsigned int f494;
    unsigned int f498;
    unsigned int f49c;
} HitObj;

extern short D_00363EC0[], D_00363EC8[], D_00363ED0[], D_00363ED8[];
extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);
extern int FUN_00188ce0(void *p);
extern void FUN_0016a000(void *p);

/* FUN_00188a00 0x188a00, 736 bytes */
short FUN_00188a00(HitObj *o)
{
    short r = -1;
    unsigned short k = 0;
    int s;
    int h = FUN_00171ab0(o->id);
    if (!(o->f49c & 0x08000100)) {
        h = FUN_00171ab0(o->id);
        k = FUN_00171b30(h, 1);
    }
    if (o->f494 & 1) return -1;
    if ((signed char)FUN_00188ce0(o)) return -1;
    if (k == 0) o->f49c &= 0xFFFBFFFF;
    if (!(o->f49c & 0x40000) && o->cnt < 2 && (k & 1)) {
        unsigned char b = 0, a = 0;
        unsigned int f;
        s = 0;
        o->f48c &= 0x9FFFFFFF;
        if (o->f8c & 2) a = 1;
        if (FUN_00171b30(h, 4)) b = 1;
        if (a ^ b) {
            if (k == 5) { s = 2; o->f48c |= 0x40000000; }
            else if (k == 9) { s = 1; o->f48c |= 0x20000000; }
        } else {
            if (k == 5) { s = 1; o->f48c |= 0x20000000; }
            else if (k == 9) { s = 2; o->f48c |= 0x40000000; }
        }
        o->cnt++;
        o->f49c |= 0x40000;
        FUN_0016a000(o);
        f = o->f48c;
        if (f & 0x80) r = D_00363EC0[s];
        else if (f & 0x100) r = D_00363EC8[s];
        else if (f & 0x200) { r = D_00363ED0[s]; FUN_00189dc0(o, 0, 2, 15, 5, 0); }
        else if (f & 0x400) { r = D_00363ED8[s]; FUN_00189dc0(o, 0, 2, 15, 5, 0); }
    }
    return r;
}
