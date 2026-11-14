/* NON-MATCHING best attempt: best 97.5%: same size (796). Left: target loads a0 (0xdc) after lhu/lbu args for FUN_0018dc80 call (ours hoists lw a0 before move s1,v0); loop ptr/counter regs a1/a2 swapped; 3 compares use 'slt at' vs ours slt v0/v1. Found: early 'return;' (garbage v0) when a->0x208-1==0; switch(t) with case 0 first; *p++*2 loop; ptr unsigned char; 0x400||0x800 shared body. Tried local h/b preload, decl order, !(a<b) vs >=. */
#include "symbols.h"
#include "camera.h"

extern char *FUN_0018a010(int p);
extern char *FUN_0018dc80(int a0, unsigned short a1, unsigned char a2, unsigned char a3);
extern int FUN_0013dc70(char *a);
extern int FUN_0013e0b0(char *a);
extern int FUN_0013e0f0(int a);
extern float math_fabsf(float x);

/* FUN_00141510 0x141510, 800 bytes */
int FUN_00141510(int unused, int mode, char *a)
{
    char *o = FUN_0018a010(*(int *)(a + 0xdc));
    int t;
    int s1;
    int s0;
    unsigned char *p;
    int i;
    int g;

    if (o == 0) {
        return 0;
    }
    if ((*(unsigned int *)(a + 0x238) & 0x400) || (*(unsigned int *)(a + 0x238) & 0x800)) {
        *(int *)(a + 0x214) = 1;
        return 1;
    }
    s1 = FUN_0013dc70(a);
    {
        unsigned short h = *(unsigned short *)(a + 0xea);
        unsigned char b = *(unsigned char *)(a + 0xf7);
        p = (unsigned char *)FUN_0018dc80(*(int *)(a + 0xdc), h, b, 0);
    }
    if (p == 0) {
        return 0;
    }
    p = p + *(unsigned short *)(o + 0xea) * 72 + s1 * 6;
    s1 = 0;
    if (mode != 4) {
        for (i = 0; i < mode + 1; i++) {
            s1 = *p++ * 2;
        }
    }
    s0 = math_fabsf(*(short *)o - *(short *)a);
    if (*(int *)(a + 0x208) - 1 == 0) {
        return;
    }
    t = FUN_0013e0b0(a);
    if (t == 2) {
        int x = *(int *)(a + 0x18);
        if (x > 0) {
            t = 0;
        } else if (x < 0) {
            t = 1;
        } else if (*(int *)(a + 0x208) != 0) {
            t = FUN_0013e0f0(*(unsigned char *)(*(int *)(a + 0x208) - 1));
        } else {
            t = 0;
        }
    }
    if (t == 2) {
        *(int *)(a + 0x214) = 1;
        return 1;
    }
    if (mode != 4) {
        switch (t) {
        case 0:
            if (!(s1 < s0)) {
                *(int *)(a + 0x214) = 1;
                return 1;
            }
            break;
        case 1:
            if (s0 >= s1) {
                *(int *)(a + 0x214) = 1;
                return 1;
            }
            break;
        }
    }
    if (t == 1 || mode == 4) {
        if (*(unsigned char *)(a + 0x8c) & 2) {
            g = g_cam.marginLeft + 45;
            switch (t) {
            case 0:
                if (*(short *)a >= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            case 1:
                if (!(g < *(short *)a)) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            }
        } else {
            g = g_cam.marginRight - 45;
            switch (t) {
            case 0:
                if (!(g < *(short *)a)) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            case 1:
                if (*(short *)a >= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
