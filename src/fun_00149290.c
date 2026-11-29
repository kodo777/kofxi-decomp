#include "symbols.h"

/* desc: Script command that zeroes the homing parameter fields on the first frame. */
int bullet_cmdClearHoming(char *a0, char *a1) {
    if (((unsigned char *)a1)[1080] & 2) {
        a1[101] = 0;
        *(int *)(a1 + 104) = 0;
        *(int *)(a1 + 108) = 0;
        *(int *)(a1 + 116) = 0;
        a1[112] = 0;
        *(int *)(a1 + 120) = 0;
        *(int *)(a1 + 124) = 0;
        *(int *)(a1 + 128) = 0;
        *(short *)(a1 + 132) = 0;
        *(short *)(a1 + 134) = 0;
    }
    return 0;
}
