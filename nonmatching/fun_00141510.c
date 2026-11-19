/* NON-MATCHING best attempt: best 97.6%: same size (796). Fixed this run: 3 'slt at' compares via operand flip (s0 <= s1 in switch1 case 0; *(short*)a <= g in switch2 case 1 and switch3 case 0) 97.5->97.6. Left: target loads lw a0,0xdc after lhu a1/move s1/lbu a2 for FUN_0018dc80 (ours hoists lw a0 first); loop ptr/counter regs a1/a2 swapped (ptr is a2, counter a1 in target). Tried this run without effect: direct call args (no h/b preload), i/p decl order, separate k/tbl locals for dc70 result and table ptr. Worse: p[i] indexing 95.7, i <= mode 84.6 (+56 bytes), while loop 85.7 (no unroll). Permuter candidate (reg alloc). */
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
    int i;
    unsigned char *p;
    int k;
    char *tbl;
    int g;

    if (o == 0) {
        return 0;
    }
    if ((*(unsigned int *)(a + 0x238) & 0x400) || (*(unsigned int *)(a + 0x238) & 0x800)) {
        *(int *)(a + 0x214) = 1;
        return 1;
    }
    k = FUN_0013dc70(a);
    tbl = FUN_0018dc80(*(int *)(a + 0xdc), *(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7), 0);
    if (tbl == 0) {
        return 0;
    }
    p = (unsigned char *)(tbl + *(unsigned short *)(o + 0xea) * 72 + k * 6);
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
            if (s0 <= s1) {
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
                if (*(short *)a <= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            }
        } else {
            g = g_cam.marginRight - 45;
            switch (t) {
            case 0:
                if (*(short *)a <= g) {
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
