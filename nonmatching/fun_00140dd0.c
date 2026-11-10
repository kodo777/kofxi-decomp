/* NON-MATCHING best attempt: best 97.8%: only lw a0,0xdc(s1) is scheduled before lhu/lbu (target loads it after lbu a2, before jal); tried temporaries, comma expr, branch inversion (worse), rand-before-sum/i init (fixed regs) */
#include "symbols.h"

extern char *FUN_0018dc80(int a0, unsigned short a1, unsigned char a2, unsigned char a3);
extern void FUN_00140350(int a, char *o);
extern void FUN_00140740(int a, char *o);
extern void FUN_001408f0(int a, char *o);
extern void FUN_00140c00(int a, char *o);

/* FUN_00140dd0 0x140DD0, 368 bytes */
void FUN_00140dd0(int idx, char *o)
{
    char *t;

    if (*(int *)(o + 0x220) != 0) {
        *(int *)(o + 0x238) = 0;
        *(int *)(o + 0x220) = 0;
    }
    if (*(int *)(o + 0x214) != 0) {
        unsigned short a1;
        unsigned char a2;
        a1 = *(unsigned short *)(o + 0xea);
        a2 = *(unsigned char *)(o + 0xf7);
        t = FUN_0018dc80(*(int *)(o + 0xdc), a1, a2, 2);
        if (t != 0) {
            unsigned char *p;
            int sum, i, r, id;
            p = (unsigned char *)t + idx * 8;
            r = 256.0f * rand_unitFloat();
            sum = 0;
            i = 0;
            for (; i < 4; i++, p += 2) {
                sum += *p;
                if (sum >= r)
                    break;
            }
            id = *(unsigned short *)p >> 8;
            *(int *)(o + 0x238) = 0;
            if (id < 2) {
                FUN_00140350(id * 5 + 10, o);
            } else if (id < 8) {
                FUN_00140740(id - 2, o);
            } else if (id < 10) {
                FUN_00140740(id + 1, o);
            } else if (id < 20) {
                FUN_001408f0(id - 9, o);
            } else {
                FUN_00140c00(id - 20, o);
            }
            *(unsigned char *)(o + 0x254) = id;
            *(int *)(o + 0x214) = 0;
            *(short *)(o + 0x20c) = 1;
        }
    } else {
        unsigned char c = *(unsigned char *)(o + 0x254);
        if (c >= 20)
            FUN_00140c00(c - 20, o);
    }
}
