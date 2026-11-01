/* NON-MATCHING best attempt: best 76.4%: structure matches (switch 0..22, hoisted field-address pointers as locals, walking ptr) but original indexes entries as (idx*19)<<3 via separate globals at 0x9cbd58/0x9cbd64/0x9cbdc8 and keeps data ptr in s0 (ours a1), i/p regs swapped; register in C had no effect. Tried: struct array, pointer locals, inline v, walking ptr, register. */
#include "symbols.h"

typedef struct EntX {
    unsigned int p0;
    unsigned int w4;
    int w8;
    unsigned int wc;
    unsigned int w10;
    unsigned int *data;
    unsigned int p18, p1c, p20, p24, p28, p2c, p30, p34, p38, p3c;
    unsigned int p40, p44, p48, p4c, p50, p54, p58, p5c, p60, p64;
    unsigned int p68;
    unsigned short h6c, h6e, h70, h72, h74;
    unsigned short pad76;
    unsigned int *next;
} EntX;

extern EntX g_ents_9cbd50[];

/* FUN_0018ec60 0x18EC60, 864 bytes */
void FUN_0018ec60(int unused, unsigned char idx)
{
    EntX *e = &g_ents_9cbd50[idx];
    register unsigned int *d;
    unsigned int *p;
    unsigned int n, i;
    unsigned short *s;
    unsigned int *q0 = &e->p0, *q4 = &e->w4, *qc = &e->wc, *q10 = &e->w10;
    unsigned int *q18 = &e->p18, *q1c = &e->p1c, *q20 = &e->p20, *q24 = &e->p24;
    unsigned int *q28 = &e->p28, *q2c = &e->p2c, *q30 = &e->p30, *q34 = &e->p34;
    unsigned int *q38 = &e->p38, *q3c = &e->p3c, *q40 = &e->p40, *q44 = &e->p44;
    unsigned int *q48 = &e->p48, *q4c = &e->p4c, *q50 = &e->p50, *q54 = &e->p54;
    unsigned int *q58 = &e->p58, *q5c = &e->p5c, *q60 = &e->p60, *q64 = &e->p64;
    unsigned short *h6c = &e->h6c, *h6e = &e->h6e, *h70 = &e->h70;
    unsigned short *h72 = &e->h72, *h74 = &e->h74;

    e->w8 = 0x500;
    e->data = e->next;
    e->next = 0;
    d = e->data;
    n = d[0];
    p = d;
    for (i = 0; i < n; i++, p++) {
        unsigned int w = p[1];
        unsigned int off = w & 0xffffff;
        unsigned char t = w >> 24;
        switch (t) {
        case 0: *q24 = (unsigned int)d + off; break;
        case 1: *q20 = (unsigned int)d + off; break;
        case 2: *q40 = (unsigned int)d + off; break;
        case 3: *q44 = (unsigned int)d + off; break;
        case 4: *q28 = (unsigned int)d + off; break;
        case 5: *q2c = (unsigned int)d + off; break;
        case 6: *q30 = (unsigned int)d + off; break;
        case 7: *q34 = (unsigned int)d + off; break;
        case 8: *q38 = (unsigned int)d + off; break;
        case 9: *q3c = (unsigned int)d + off; break;
        case 10: *q18 = (unsigned int)d + off; break;
        case 11: *q1c = (unsigned int)d + off; break;
        case 12:
            s = (unsigned short *)((unsigned int)d + off);
            *h6c = s[0];
            *h6e = s[1];
            *h70 = s[2];
            *h72 = s[3];
            *qc = s[4];
            *q10 = s[5];
            *h74 = s[6];
            break;
        case 13: *q50 = (unsigned int)d + off; break;
        case 14: *q48 = (unsigned int)d + off; break;
        case 15: *q54 = (unsigned int)d + off; break;
        case 16: *q4c = (unsigned int)d + off; break;
        case 17: *q58 = (unsigned int)d + off; break;
        case 18: *q5c = (unsigned int)d + off; break;
        case 19: *q60 = (unsigned int)d + off; break;
        case 20: *q64 = (unsigned int)d + off; break;
        case 22:
            *q4 = *h6c;
            *q4 = *h6e;
            *q0 = (unsigned int)d + off;
            break;
        }
    }
}
