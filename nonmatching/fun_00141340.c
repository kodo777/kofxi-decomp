/* NON-MATCHING best attempt: best 99.9%: only tail differs (lhu v0 / slti at / bnezl at, move v0,zero). Tried: s0=0;if(>0x64){store;s0=1} (lhu v1, bnez); f=0;if(>=0x65) f=store=1 (slti v1, bnez); if(<0x65) return 0; store; return 1 and if(<=0x64) return 0; return store=1 and if/else f (all: beqzl inverted + extra b, epilogue moves by 4); if(>0x64) return store=1; return 0 (extra b only, 99.1%) */
#include "symbols.h"

extern int FUN_0013e750(int a, int i);
extern int FUN_0013f9b0(char *a);
extern void FUN_0013f8a0(char *a);
extern int FUN_0013e850(int a);

int FUN_00141340(int a0, int a1, char *p)
{
    int s0;
    int f;
    if (*(short *)(p + 0x20c) != 0) {
        return 0;
    }
    s0 = FUN_0013f9b0(p);
    if (FUN_0013e750(((unsigned char *)*(int *)(p + 0x208))[1], 6) ||
        FUN_0013e750(((unsigned char *)*(int *)(p + 0x208))[0], 6)) {
        *(short *)(p + 0x20c) = 0;
        *(int *)(p + 0x214) = 0;
        *(int *)(p + 0x238) = 0;
        return 2;
    }
    f = *(int *)(p + 0x490);
    if (!(f & 2) && !(f & 0x2000)) {
        *(short *)(p + 0x248) = 0;
        *(short *)(p + 0x24a) = 0;
        f = *(int *)(p + 0x238);
        if (!(f & 0x80)) {
            *(int *)(p + 0x214) = 1;
        } else if (f & 0x200) {
            *(int *)(p + 0x214) = 1;
        } else {
            *(int *)(p + 0x214) = 0;
            *(int *)(p + 0x220) = 1;
        }
        return 2;
    }
    if (s0 == 1) {
        return 0;
    }
    f = *(int *)(p + 0x238);
    if ((f & 0x80) && (f & 0x4000)) {
        *(int *)(p + 0x214) = 0;
        *(int *)(p + 0x220) = 1;
        *(short *)(p + 0x22a) = *(short *)(p + 0x228);
        *(short *)(p + 0x228) = 0;
        return 2;
    }
    if (*(unsigned char *)(p + 0x282) != 0) {
        FUN_0013f8a0(p);
    } else if (*(unsigned char *)(p + 0x281) & 0x10) {
        FUN_0013f8a0(p);
    } else {
        f = *(int *)(p + 0x494);
        if ((f & 0x20000) && (f & 0x08000000) && FUN_0013e850((int)p) != 0) {
            *(int *)(p + 0x23c) |= 0x10000;
            FUN_0013f8a0(p);
        }
    }
    s0 = 0;
    if (*(unsigned short *)(p + 0x226) > 0x64) {
        *(int *)(p + 0x214) = 1;
        s0 = 1;
    }
    return s0;
}
