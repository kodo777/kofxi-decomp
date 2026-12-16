/* NON-MATCHING best attempt: best 99.9%: fixed the 128.0f*g block with 'j = s->f414c; j += (unsigned short)(128.0f * g) - 128; FUN_001ba088(*h, j);' (load before conversion -> lw a1 in bc1t slot, 93.3->99.9). Inline arg and a static inline helper gave no change. Only remaining diff (attempt limit hit, unverified): first test reads 0x419F04 = g_slots[0].f4144, ours g_slots[1].f4144 -> change the index [1] to [0] in the first if; should be a full match */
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
                                    j = s->f414c;
                                    j += (unsigned short)(128.0f * g) - 128;
                                    FUN_001ba088(*h, j);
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
