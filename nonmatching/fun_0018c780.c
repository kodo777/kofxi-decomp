/* NON-MATCHING best attempt: best 21.3%: stack frame 0xc0 vs 0xd0 (target spills kind to sp+0xbf, 9 saved regs, dispatch tests 2,1,0 with beql); regs shift from there. Tried switch (tests 0,1,2), if-chain, volatile kind, e020 proto (int,ushort,int), s0 as unsigned int. Untried: case order 0,1,2 in switch, kind as char/int, extra live local forcing s8 pressure */
#include "symbols.h"

typedef struct Ob18c {
    char pad0[0xdc];
    unsigned int fDC;
    char pad1[0xea - 0xe0];
    unsigned short fEA;
    char pad2[0xf8 - 0xec];
    unsigned int fF8;
    char pad3[0x36f - 0xfc];
    unsigned char f36F;
    char pad4[0x494 - 0x370];
    unsigned int f494;
    char pad5[0x4dc - 0x498];
    short f4DC;
    char pad6[0x4ec - 0x4de];
    short f4EC;
    short f4EE;
    char pad7[0x518 - 0x4f0];
    struct Ob18c *f518;
} Ob18c;

typedef struct Buf18c {
    char pad[8];
    char c8;
    short ca;
    short cc;
} Buf18c;

extern void *FUN_0019f590(void *p, int v, int n);
extern Ob18c *FUN_00189fe0(unsigned int a);
extern unsigned int FUN_0018de80(Ob18c *o);
extern short FUN_0018e020(int a, unsigned short b, int c);
extern int FUN_0018c2d0(unsigned int, int, int, unsigned int, int, int, int, int, void *);
extern int FUN_0018c4d0(unsigned int, int, int, unsigned int, int, int, int, int, void *);
extern int FUN_0018c600(unsigned int, int, int, unsigned int, int, int, int, int, void *);
extern int FUN_00190d70(int a);
extern int FUN_00190dd0(unsigned int a, int b);
extern short maxS16(short a, short b);
extern void side_addI44(int side, int n);
extern void FUN_001761c0(int side, void *p);

/* FUN_0018c780 0x18C780, 1184 bytes */
void FUN_0018c780(Ob18c *a, unsigned char kind)
{
    Buf18c buf;
    int fp = 0;
    int s7 = 0;
    int s6 = 0;
    int s2 = 0;
    int s1;
    Ob18c *s4;
    Ob18c *s3;
    unsigned int s0;

    FUN_0019f590(&buf, 0, 14);
    s4 = a->f518;
    s3 = FUN_00189fe0(s4->fDC);
    s0 = a->f36F;
    if (s4 != 0) {
        {
        if (kind == 2) {
            short x = FUN_0018e020(s4->fEA, s0, 11);
            if (x != 0) {
                short v = x / 4;
                if (v == 0) {
                    s3->f4DC = s3->f4DC + 1;
                } else {
                    s3->f4DC = s3->f4DC + v;
                }
            }
            s1 = 3;
            a->f4DC = a->f4DC + 1;
            s2 = (short) FUN_0018c2d0(FUN_0018de80(a), a->fEA, a->fF8, FUN_0018de80(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            s7 = 0;
        } else if (kind == 1) {
            short x = FUN_0018e020(s4->fEA, s0, 11);
            if (x != 0) {
                short v = x / 4;
                if (v == 0) {
                    s3->f4DC = s3->f4DC + 1;
                } else {
                    s3->f4DC = s3->f4DC + v;
                }
            }
            s1 = 2;
            a->f4DC = a->f4DC + 1;
            s2 = (short) FUN_0018c2d0(FUN_0018de80(a), a->fEA, a->fF8, FUN_0018de80(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            s7 = (short) FUN_0018c4d0(FUN_0018de80(a), a->fEA, a->fF8, FUN_0018de80(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
        } else if (kind == 0) {
            int t;
            s3->f4DC = s3->f4DC + FUN_0018e020(s4->fEA, s0, 11);
            a->f4DC = a->f4DC + (short) (FUN_0018e020(s4->fEA, s0, 13) + 1);
            if (s4->f494 & 0x400000) {
                s1 = 1;
            } else {
                s1 = 0;
            }
            s2 = (short) FUN_0018c2d0(FUN_0018de80(a), a->fEA, a->fF8, FUN_0018de80(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            s6 = (short) FUN_0018c600(FUN_0018de80(a), a->fEA, a->fF8, FUN_0018de80(s4), s4->fEA, s3->fF8, a->f36F, s1, &buf);
            fp = (short) FUN_0018e020(s4->fEA, s0, 15) * 100;
            t = FUN_00190d70((short) s2);
            a->f4EC = a->f4EC - (short) FUN_00190dd0(s4->fDC, t);
            a->f4EE = maxS16(a->f4EE, (short) t);
        }
        }
        if (s4->fDC & 0x100000) {
            s6 = 0;
            s7 = 0;
            fp = 0;
        }
        if (s4->fF8 & 0x800008) {
            s6 = 0;
        }
        *(short *) ((char *) a + 0x4a8) = *(short *) ((char *) a + 0x4a8) + s2;
        *(short *) ((char *) a + 0x4bc) = *(short *) ((char *) a + 0x4bc) + s6;
        *(short *) ((char *) a + 0x4c4) = *(short *) ((char *) a + 0x4c4) + s7;
        side_addI44((s4->fDC & 0xc) >> 2, fp);
        buf.c8 = s1;
        buf.ca = -(short) s6;
        buf.cc = -(short) s7;
        FUN_001761c0((s4->fDC & 0xc) >> 2, &buf);
    }
}
