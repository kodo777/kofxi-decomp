/* NON-MATCHING best attempt: best 99.6%: only float reg swap (f0/f1) for val load/100.0f const/div operand order; diag says const temp n36 must colour before val temp n37. Tried: s decl split, s before i (worse), float f=index var, (e++)->val. Struct {float index; float val}, p0/p1 locals, v[4] stack. */
#include "symbols.h"

/* FUN_0030bcc0 0x30BCC0, 272 bytes */
typedef struct {
    float index;
    float val;
} Elem30bcc0;

typedef struct {
    char pad0[0x114];
    char *unk114;
    char *unk118;
} Obj30bcc0;

extern void FUN_00103398(float *, void *, void *);
extern void FUN_001038a8(void *, void *, float *);

void FUN_0030bcc0(Obj30bcc0 *obj, void *a, Elem30bcc0 *e, int count)
{
    char *p1 = obj->unk118;
    char *p0 = obj->unk114;
    float v[4];

    while (count--) {
        float s;
        unsigned int i;

        i = e->index;
        s = (e++)->val / 100.0f;
        FUN_00103398(v, a, p0 + i * 16);
        FUN_001039e0(s, v, v);
        FUN_001038a8(p1 + i * 16, p1 + i * 16, v);
    }
}
