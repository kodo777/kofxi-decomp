#include "symbols.h"

/* result_cmdSetupObjType2 0x17AD60, 240 bytes */
typedef struct A { char p0[4]; short s4, s6, s8, sA, sC, sE; char p10[4]; short s14, s16, s18, s1A, s1C, s1E, s20, s22; } A;
typedef struct B {
    char p0[0x18]; char c18; char p19[3]; int i1c; char p20[4]; float f24, f28; char p2c[4];
    short s30, s32, s34, s36, s38, s3A, s3C, s3E; char p40[4]; char c44, c45; short s46, s48;
    char p4a[0x62]; char cAC; char pAD[0xB]; unsigned int iB8; char pBC[0x14]; char cD0, cD1, cD2; char pD3; unsigned short sD4;
} B;

/* desc: Script command that initialises an object as type 2 from the command's parameters. */
void *result_cmdSetupObjType2(A *a, B *b)
{
    b->i1c = 0;
    b->s34 = a->s4;
    b->s36 = a->s6;
    b->s38 = a->s8;
    b->s3A = a->sA;
    b->s30 = a->sC;
    b->s32 = a->sE;
    b->s46 = a->s14;
    b->s48 = a->s16;
    b->cAC = a->s18;
    b->cD0 = a->s1A;
    b->cD1 = a->s1C;
    b->cD2 = a->s1E;
    b->s3C = a->s20;
    b->s3E = a->s22;
    b->c18 = 2;
    b->c44 = 0;
    b->c45 = 0;
    b->sD4 = b->s32 >> 1;
    b->f24 = b->s38 + b->sD4;
    b->f28 = b->s34 + b->sD4;
    b->iB8 &= ~0x40;
    g_9bb578 = 1;
    return a + 1;
}
