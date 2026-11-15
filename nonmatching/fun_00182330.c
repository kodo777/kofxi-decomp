/* NON-MATCHING best attempt: best 98.7%: only loop-1 register swap left (target q=a2,i=a3; ours q=a3,i=a2; temps shift) plus jump table rodata not owned (unit started without --rodata 0x3DE760). Found: cases 1,3 of the 6-case switch fall through (no break), q pointer walks volatile g_363ca0, s1 is int, if(!(s1&0x8000)){..}else{small}. Tried decl order of q/i. */
#include "symbols.h"

extern volatile int g_363ca0[];
extern void FUN_0015ef60(unsigned short a, int *b);
extern void FUN_0017e980(void *p);
extern void FUN_0017f860(void *p, unsigned short v);
extern void FUN_00181cd0();

typedef struct S182330 {
    char p0[2];
    short s2;
    char p1[0x48C - 4];
    unsigned f48c;
    char p2[0x498 - 0x490];
    unsigned f498;
    char p3[0x4F0 - 0x49C];
    unsigned char b4f0;
    char p4[0x510 - 0x4F1];
    short *pc;
    int *unk514;
    short *f518;
    char p5[0x530 - 0x51C];
    unsigned f530;
    char p6[4];
    unsigned f538;
    unsigned short s53c;
    char p7[2];
    unsigned char n3;
    char p8[3];
    int l3[6];
    unsigned char n2;
    char p9[3];
    int l2[6];
} S182330;

/* FUN_00182330 0x182330, 1296 bytes */
void FUN_00182330(S182330 *p, int arg)
{
    int n3 = 0, n2 = 0;
    int s1;
    unsigned s0;
    int i, j;
    volatile int *q;

    s1 = (unsigned short)(*p->pc++ | (p->f538 & 0x4000));
    if (!(s1 & 0x8000)) {
        s0 = (unsigned short)*p->pc++;
        p->f538 = (s0 << 16) | s1;

        if (p->f530 & 0x100) {
            p->f498 &= ~0x2000;
        } else if (p->b4f0 & 0xC0) {
            p->f498 &= ~0x2000;
        } else if (p->f538 & 0x2000) {
            p->f498 |= 0x2000;
        } else {
            p->f498 &= ~0x2000;
        }

        i = (p->f538 & 0x30000000) >> 28;
        if (i) {
            switch (i) {
            case 1:
                p->f48c &= ~0x1C;
                break;
            case 2:
                p->f48c &= ~0x1C;
                p->f48c |= 8;
                break;
            }
        }

        p->s53c = *p->pc++;
        FUN_0015ef60(p->s53c, (int *)((char *)p + 616));
        FUN_0017e980(p);

        for (i = 0, q = g_363ca0; i < 6; i++, q++) {
            if ((s1 >> i) & 1) {
                switch (i) {
                case 0:
                    p->l3[n3++] = *q; p->n3 = n3; p->f530 &= ~0x20000;
                    break;
                case 1:
                    p->l2[n2++] = *q; p->n2 = n2; p->f530 |= 0x20000;
                case 2:
                    p->l3[n3++] = *q; p->n3 = n3; p->f530 &= ~0x20000;
                    break;
                case 3:
                    p->l2[n2++] = *q; p->n2 = n2; p->f530 |= 0x20000;
                case 4:
                    p->l3[n3++] = *q; p->n3 = n3; p->f530 &= ~0x20000;
                    break;
                case 5:
                    p->l2[n2++] = *q; p->n2 = n2; p->f530 |= 0x20000;
                    break;
                }
            }
        }

        for (i = 10, q = g_363ca0 + 10; i < 13; i++, q++) {
            if ((s1 >> i) & 1) {
                switch (i - 10) {
                case 0:
                    p->l3[n3++] = q[-4]; p->n3 = n3; p->f530 &= ~0x20000;
                    break;
                case 1:
                    p->l3[n3++] = q[-4]; p->n3 = n3; p->f530 &= ~0x20000;
                    break;
                case 2:
                    p->l2[n2++] = q[-4]; p->n2 = n2; p->f530 |= 0x20000;
                    break;
                }
            }
        }

        for (j = 4, q = g_363ca0 + 4; j < 12; j++, q++) {
            if ((s0 >> j) & 1) {
                if (j % 2) {
                    p->l2[n2++] = q[5]; p->n2 = n2; p->f530 |= 0x20000;
                } else {
                    p->l3[n3++] = q[5]; p->n3 = n3; p->f530 &= ~0x20000;
                }
            }
        }

        if (n3 == 0 && n2 == 0) {
            p->l3[0] = (int)FUN_00181cd0;
            p->n3 = 1;
        }
        if (p->f538 & 0xC0) {
            p->n3 = n3;
            if (arg)
                FUN_0017f860(p, (unsigned short)(((unsigned short)((p->f538 >> 6) << 2)) & 0xC));
        }
        if (p->f538 & 0x100)
            p->s2 = 0x2A0;
        if (p->f538 & 0x200) {
            if (p->f518)
                p->f518[1] = 0x2A0;
        }
    } else {
        p->f538 = (p->f538 & 0xF0000) | s1;
    }
}
