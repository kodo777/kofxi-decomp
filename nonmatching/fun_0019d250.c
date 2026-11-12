/* NON-MATCHING best attempt: best 99.9%: same size, 3 branch-target diffs only (case 1 beq goes to dead li/b block instead of end; 2nd switch's g_9bda08==7 bne target). for-loop for bit scan, switch cases ordered 0,1,2; else-form v=6/v=1 in 1st block, v=1;if(7)v=6 in 2nd. not matched */
#include "symbols.h"

extern unsigned char FUN_0018a1c0(void);
extern unsigned char FUN_0018a490(void);
extern unsigned char sides_getB06Mask(void);
extern void FUN_0019eaf0(void);
extern void FUN_0019ec00(void);
extern void FUN_0019ecc0(void);
extern signed char g_9bda08;
extern unsigned short g_9bda88;

/* FUN_0019d250 0x19D250, 480 bytes */
int FUN_0019d250(void)
{
    int a;
    int v;
    unsigned char i;
    unsigned char r;

    if (g_sceneId == 0x102) {
        return 1;
    }
    a = FUN_0018a1c0() & 3;
    i = 0;
    for (i = 0; i < 4; i++) {
        if (g_9bdb10 & (1 << i)) {
            break;
        }
    }
    if (a != 0) {
        r = FUN_0018a490();
        if (g_1d4d918 & 0x10000) {
        } else {
            switch (r) {
            case 0:
                if (g_9bda08 == 7) {
                    v = 6;
                } else {
                    v = 1;
                }
                return v;
            case 1:
            case 2:
                return 1;
            }
        }
        switch (r) {
        case 0:
            v = 1;
            if (g_9bda08 == 7) {
                v = 6;
            }
            return v;
        case 1:
        case 2:
            return 1;
        }
    }
    if (sides_getB06Mask() & 0xFF) {
        return 2;
    }
    if (g_gameMode == 1 || g_gameMode == 3 || g_gameMode == 5) {
        FUN_0019eaf0();
        return 8;
    }
    FUN_0019ec00();
    FUN_0019ecc0();
    if (g_9bda88 & 3) {
        return 7;
    }
    return 4;
}
