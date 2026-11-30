/* NON-MATCHING best attempt: best 93.3%: if (g) instead of 0.0f != g fixes c.eq.s operand order (93.2->93.3). Remaining: only the 128.0f*g -> ushort block (target lui 0x4f00 after mtc1/mul, lw a1,f414c in bc1t delay slot, ours bc1tl + late lw v0). Tried with no change: int a = s->f414c temp before the conversion; inline (unsigned short)(unsigned short)(128.0f*g) in the call arg; g != 0.0f. Next: v as int/unsigned int, a different f414c member type (unsigned/short view), pragma/permuter */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define snd_calcStagePan FUN_0014d660_shared_h
#define snd_calcPanGain FUN_0014d7d0_shared_h
#include "symbols.h"
#undef snd_calcStagePan
#undef snd_calcPanGain
#include "slot.h"

extern unsigned char g_415d18;
extern int FUN_001b9370(int);
extern void FUN_001284a8(char *, ...);
extern void slots_clearEntry(int);
extern float snd_calcStagePan(int);
extern void FUN_0014d700(float, int);
extern float snd_calcPanGain(float);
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
                slots_clearEntry(i);
            } else {
                p = (char *)s->f4140;
                if (p != 0) {
                    switch (s->f4156) {
                    case 1:
                        if (s->f415c != 0) {
                            f = snd_calcStagePan(s->f415c);
                            fl = &s->f4158;
                            if (*fl & 0x40000000) {
                                FUN_0014d700(f, i);
                            }
                            if (*fl & 0x20000000) {
                                g = snd_calcPanGain(f);
                                if (g) {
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
                    slots_clearEntry(i);
                }
            }
            if ((*fm & 0x40000000) && (*(unsigned int *)(p + 0x494) & 1)) {
                FUN_001b9280(*h);
                slots_clearEntry(i);
            }
            if ((*fm & 0x20000000) && (*(unsigned short *)(p + 0xEC) != (unsigned short)s->f4148)) {
                FUN_001b9280(*h);
                slots_clearEntry(i);
            }
        }
    }
    return i;
}
