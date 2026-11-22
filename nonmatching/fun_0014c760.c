/* NON-MATCHING best attempt: best 93.2%: only the 128.0f*g -> ushort block differs (target loads f414c into a1 in the bc1t delay slot before trunc and keeps 0x4f00 lui after mtc1; c.eq.s g,0 operand order; ours bc1tl). Gains: FUN_001b9370 takes ONE arg (a1 andi is the index (uchar)i, not an arg); int i with (i+1)&0xff + g_slots[(unsigned char)i]; single-case switch(f4156){case 1:} gives the beq+b shape; pointer temps fl=&s->f4158, fm=&s->f4144 give s3; decl order p before h fixes s0/s1, hit before j fixes a2/a3; int return. Next: inline (unsigned short)(128.0f*g) in the call arg, or a temp for s->f414c before the conversion */
#include "symbols.h"
#include "slot.h"

extern unsigned char g_415d18;
extern int FUN_001b9370(int);
extern void FUN_001284a8(char *, ...);
extern void FUN_0014ca70(int);
extern float FUN_0014d660(int);
extern void FUN_0014d700(float, int);
extern float FUN_0014d7d0(float);
extern void FUN_001b9280(int);
extern void FUN_001ba088(int, int);

/* FUN_0014c760 0x14C760, 784 bytes */
int FUN_0014c760(void)
{
    int i;
    Slot *s;
    char *p;
    int *h;
    unsigned char *c;
    int r;
    int *fl;
    unsigned int *fm;
    int hit;
    int j;
    unsigned int m;
    float f;
    float g;
    unsigned short v;

    if ((*(unsigned char *)&g_slots[1].f4144) != 47 && (*(unsigned char *)&g_slots[4].f4144) != 47) {
        g_415d18 = 0;
    }
    for (i = 0; i < 14; i = (i + 1) & 0xff) {
        s = &g_slots[(unsigned char)i];
        if (s->f0 == 171) {
            c = &s->f4155;
            if (*c != 255) {
                *c += 1;
            }
            h = &s->f4;
            r = FUN_001b9370(*h);
            if (r == 6) {
                FUN_001284a8(s_3dcf40);
            }
            if (r == 5 || r == 0) {
                FUN_0014ca70(i);
            } else {
                p = (char *)s->f4140;
                if (p != 0) {
                    switch (s->f4156) {
                    case 1:
                        if (s->f415c != 0) {
                            f = FUN_0014d660(s->f415c);
                            fl = &s->f4158;
                            if (*fl & 0x40000000) {
                                FUN_0014d700(f, i);
                            }
                            if (*fl & 0x20000000) {
                                g = FUN_0014d7d0(f);
                                if (0.0f != g) {
                                    v = 128.0f * g;
                                    FUN_001ba088(*h, s->f414c + (v - 128));
                                }
                            }
                        }
                        break;
                    }
                }
            }
            hit = 0;
            fm = &s->f4144;
            m = (*fm & 0xF0000) >> 16;
            if (m != 0) {
                for (j = 0; j < 4; j++) {
                    if ((m & (1 << j)) && (*(unsigned char *)(p + 0x286) & (1 << j))) {
                        hit = 1;
                    }
                }
                if (hit != 0) {
                    FUN_001b9280(*h);
                    FUN_0014ca70(i);
                }
            }
            if ((*fm & 0x40000000) && (*(unsigned int *)(p + 0x494) & 1)) {
                FUN_001b9280(*h);
                FUN_0014ca70(i);
            }
            if ((*fm & 0x20000000) && (*(unsigned short *)(p + 0xEC) != (unsigned short)s->f4148)) {
                FUN_001b9280(*h);
                FUN_0014ca70(i);
            }
        }
    }
    return i;
}
