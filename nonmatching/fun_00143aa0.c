/* NON-MATCHING best attempt: best 97.2%: param register copies differ (target copies a0->t0,a1->t2, ours a0->a4 only, 4 bytes short); callee proto with short/ushort args and float arg passed directly gave 97.2%; register/local copies, inline helper, struct types did not help */
#include "symbols.h"

extern void FUN_00142520(unsigned short a, unsigned short b, unsigned short c, short d, short e, unsigned short f);

typedef struct { unsigned short v[6]; } P;
typedef struct { char pad[0x90]; float x, y; } Q;

/* FUN_00143aa0 0x143AA0, 224 bytes */
int FUN_00143aa0(P *a, Q *b)
{
    register P *p = a;
    register Q *q = b;
    if (*((unsigned char *)q + 0x438) & 2) {
        FUN_00142520(p->v[0], p->v[1], p->v[2],
                     (float)(unsigned int)p->v[3] * q->x,
                     (float)(unsigned int)p->v[4] * q->y,
                     p->v[5]);
    }
    return 6;
}
