/* NON-MATCHING best attempt: best 92.1%: only load order differs (lw a0,0xdc(s2) scheduled before lhu a1/lbu a2 in both FUN_0018dc80 calls; target loads a0 last). Tried locals for args, int/void* link, struct view, separate stores */
#include "symbols.h"

typedef struct K {
    short x;
    char pad0[0xdc - 2];
    void *link;
    char pad1[0xea - 0xe0];
    unsigned short id;
    char pad2[0xf7 - 0xec];
    unsigned char kind;
    char pad3[0x255 - 0xf8];
    char out;
} K;

extern K *FUN_0018a010(void *);
extern char *FUN_0018dc80(void *, unsigned short, unsigned char, unsigned char);
extern int FUN_0013e8b0(K *, K *, int, int);
extern int FUN_0013dc70(K *);
extern float math_fabsf(float x);

/* FUN_0013da20 0x13DA20, 336 bytes */
int FUN_0013da20(K *p)
{
    K *o = FUN_0018a010(p->link);
    char *t;
    int r, d, i;
    unsigned char *q;
    if (o == 0) return 0;
    {
        unsigned short e = p->id;
        unsigned char f = p->kind;
        void *l = p->link;
        t = FUN_0018dc80(l, e, f, 0);
    }
    if (t == 0) return 0;
    t = t + o->id * 0x48;
    r = FUN_0013e8b0(p, o, *(unsigned char *)(t + 0x3c) * 2, *(unsigned char *)(t + 0x42) * 2);
    if (r != 0) {
        r = r + 4;
        p->out = r;
        return r;
    } else {
        d = (int)math_fabsf((float)(o->x - p->x));
        r = FUN_0013dc70(p);
        t = FUN_0018dc80(p->link, p->id, p->kind, 0);
        if (t == 0) return 0;
        q = (unsigned char *)(t + o->id * 0x48 + r * 6);
        for (i = 0; i < 4; i++) {
            if (!(*q * 2 < d)) break;
            q++;
        }
        r = i;
    }
    p->out = r;
    return r;
}
