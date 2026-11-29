#include "symbols.h"

typedef struct SrcA {
    char _0[4];
    short s4, s6, s8, sA, sC, sE, s10, s12, s14, s16, s18, s1A, s1C, s1E, s20, s22, s24, s26, s28, s2A, s2C, s2E, s30;
} SrcA;

typedef struct DstA {
    char _0[0x18];
    unsigned char b18, b19;
    char _1a[2];
    int w1C;
    char _20[4];
    float f24, f28;
    char _2c[4];
    short s30, s32, s34, s36, s38, s3A, s3C, s3E, s40, s42;
    unsigned char b44, b45;
    short s46, s48;
    char _4a[0xAC - 0x4A];
    unsigned char bAC;
    char _ad[3];
    int wB0;
    char _b4[4];
    unsigned int wB8;
    char _bc[4];
    unsigned char bC0[8];
    unsigned char bC8[6];
} DstA;

/* real layout: 0xC4 is int, 0xC8.. bytes; kept simple below */
/* desc: Script command that initialises an object as type 1 from the command's parameters. */
void *result_cmdSetupObjType1(SrcA *a, DstA *b) {
    unsigned char *p;
    unsigned char *q = (unsigned char *)b + 0xC0;
    b->w1C = 0;
    b->s34 = a->s4;
    b->s36 = a->s6;
    b->s38 = a->s8;
    b->s3A = a->sA;
    b->s30 = a->sC;
    b->s32 = a->sE;
    b->f24 = a->s10;
    b->f28 = a->s12;
    b->s46 = a->s14;
    b->s48 = a->s16;
    b->bAC = a->s18;
    *(int *)((char *)b + 0xC4) = a->s1A;
    ((char *)b)[0xC8] = a->s1C;
    ((char *)b)[0xC9] = a->s1E;
    ((char *)b)[0xCA] = a->s20;
    ((char *)b)[0xCB] = a->s22;
    ((char *)b)[0xCC] = a->s24;
    ((char *)b)[0xCD] = a->s26;
    b->wB0 = a->s28;
    b->s40 = a->s2A;
    b->s42 = a->s2C;
    b->s3C = a->s2E;
    b->s3E = a->s30;
    b->b18 = 1;
    b->b44 = 0;
    b->b45 = 0;
    b->wB8 &= ~0x40;
    p = (unsigned char *)&g_9bb580[b->b19 * 2];
    if (b->s3C >= 480 && b->s3E >= 640 &&
        q[8] == 0 && q[9] == 0 && q[10] == 0 && q[11] == 0 && q[12] == 0 && q[13] == 0) {
        p[1] = b->bAC;
        p[0] = 1;
        if (g_9bb570 < b->b19) {
            g_9bb570 = b->b19;
        }
    }
    g_9bb578 = 1;
    return (char *)a + 0x32;
}
