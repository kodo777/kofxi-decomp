#include "symbols.h"
#include "challenge.h"

extern unsigned short FUN_00169fd0();
extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);
extern int FUN_00188680(void *a);
extern int FUN_00164c60(void *a, int b, int c);

/* FUN_001884c0 0x1884c0, 448 bytes */
short FUN_001884c0(void *arg0)
{
    unsigned short r;
    unsigned short s1;
    int s0 = 0;
    char *p = (char *)arg0;

    if (!(*(unsigned int *)(p + 0x49c) & 0x08000100)) {
        r = FUN_00169fd0();
        if (r != 0xffff) {
            return r;
        }
    }
    if (g_gameMode == 7 && (*(volatile unsigned char *)&g_challenge.b0b)) {
        s1 = 0;
    } else if (*(unsigned int *)(p + 0x49c) & 0x08000100) {
        s1 = 0;
    } else {
        s1 = FUN_00171b30(FUN_00171ab0(*(int *)(p + 0xdc)), 1);
    }
    if (FUN_00188680(arg0)) {
        return -1;
    }
    if (*(unsigned int *)(p + 0x48c) & 0x100000) {
        if (*(short *)(p + 0x4fc) >= 0) {
            *(short *)(p + 0x4fc) -= 1;
        }
        if (*(short *)(p + 0x4fc) < 0) {
            if (!(FUN_00171b30(FUN_00171ab0(*(int *)(p + 0xdc)), 4) & 1)) {
                s0 = 2;
            }
            if ((*(unsigned char *)(p + 0x8c) ^ s0) & 2) {
                if (!(s1 & 4) && FUN_00164c60(arg0, 31, 0)) {
                    return 31;
                }
            } else {
                if (!(s1 & 8) && FUN_00164c60(arg0, 31, 0)) {
                    return 31;
                }
            }
        }
    }
    return -1;
}
