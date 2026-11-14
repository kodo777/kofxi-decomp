/* NON-MATCHING best attempt: best 85.2%: register allocation (target s4=slot s2=i s1=actor s0=&f4 s3=r; ours rotates), extra andi a1 on i arg, empty-then 'if (f4156 != 1) {} else' shape (beq+b) not reproduced; tried int i with (i+1)&0xff, k=(uchar)i, h=&s->f4 before/after call, c=&f4155 pointer */
#include "symbols.h"
#include "slot.h"

extern unsigned char g_415d18;
extern int FUN_001b9370(int, int);
extern void FUN_001284a8(char *, ...);
extern void FUN_0014ca70(int);
extern float FUN_0014d660(int);
extern void FUN_0014d700(float, int);
extern float FUN_0014d7d0(float);
extern void FUN_001b9280(int);
extern void FUN_001ba088(int, int);

/* FUN_0014c760 0x14C760, 784 bytes */
unsigned char FUN_0014c760(void)
{
    int i;
    unsigned char k;
    Slot *s;
    int *h;
    unsigned char *c;
    char *p;
    int r;
    int j;
    int hit;
    unsigned int m;
    float f;
    float g;
    unsigned short v;

    if ((*(unsigned char *)&g_slots[1].f4144) != 47 && (*(unsigned char *)&g_slots[4].f4144) != 47) {
        g_415d18 = 0;
    }
    for (i = 0; i < 14; i = (i + 1) & 0xff) {
        k = i;
        s = &g_slots[k];
        if (s->f0 == 171) {
            c = &s->f4155;
            if (*c != 255) {
                *c += 1;
            }
            h = &s->f4;
            r = FUN_001b9370(*h, k);
            if (r == 6) {
                FUN_001284a8(s_3dcf40);
            }
            if (r == 5 || r == 0) {
                FUN_0014ca70(i);
            } else {
                p = (char *)s->f4140;
                if (p != 0) {
                    if (s->f4156 == 1 && s->f415c != 0) {
                        f = FUN_0014d660(s->f415c);
                        if (s->f4158 & 0x40000000) {
                            FUN_0014d700(f, i);
                        }
                        if (s->f4158 & 0x20000000) {
                            g = FUN_0014d7d0(f);
                            if (g != 0.0f) {
                                v = 128.0f * g;
                                FUN_001ba088(*h, s->f414c + (v - 128));
                            }
                        }
                    }
                }
            }
            hit = 0;
            m = (s->f4144 & 0xF0000) >> 16;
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
            if ((s->f4144 & 0x40000000) && (*(unsigned int *)(p + 0x494) & 1)) {
                FUN_001b9280(*h);
                FUN_0014ca70(i);
            }
            if ((s->f4144 & 0x20000000) && (*(unsigned short *)(p + 0xEC) != (unsigned short)s->f4148)) {
                FUN_001b9280(*h);
                FUN_0014ca70(i);
            }
        }
    }
    return i;
}
