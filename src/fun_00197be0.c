#include "symbols.h"
#include "challenge.h"

extern short FUN_00197cf0(int a, int b);
extern int FUN_00197e00(int a, int b);

/* FUN_00197be0 0x197BE0, 272 bytes */
void FUN_00197be0(void)
{
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            int *p = g_sides[i].memberPtr[j];
            if (p != 0) {
                *((unsigned char *)((int *)p[4]) + 0x3A6) = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (FUN_00197cf0(i, j) == 0) {
                FUN_00197e00(i, j);
                if (g_gameMode == 7 && (g_challenge.flags & 0x08000000)) {
                    g_challenge.w0c |= 0x08000000;
                }
            }
        }
    }
}
