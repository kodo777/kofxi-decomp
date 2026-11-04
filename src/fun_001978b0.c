#include "symbols.h"
extern void FUN_00197950(void *obj, int side);

void FUN_001978b0(void) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            int *m = g_sides[i].memberPtr[j];
            if (m != 0) {
                char *o = *(char **)((char *)m + 0x10);
                if ((*(unsigned short *)(o + 0x3a4) & 0x38) == 0) {
                    FUN_00197950(o, i);
                }
            }
        }
    }
}
