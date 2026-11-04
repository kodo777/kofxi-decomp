#include "symbols.h"

extern short g_9bdb18;

int FUN_001499f0(unsigned short *a0, char *a1) {
    int k = a0[0];
    unsigned short v = a0[1];
    if (*(int *)(a1 + 28) > 0) {
        if (k != 0) {
            *(short *)(a1 + 2) = g_stage.marginTop + v;
        } else {
            *(short *)(a1 + 2) = g_9bdb18 + v;
        }
    }
    *(int *)(a1 + 76) = 0;
    return 2;
}
