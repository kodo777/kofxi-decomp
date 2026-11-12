#include "symbols.h"
#include "challenge.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);
extern int FUN_00188f40(char *p, short idx);
extern int FUN_00188f90(char *p);
extern int FUN_0018b570(char *p);

/* FUN_00188d60 0x188D60, 480 bytes */
int FUN_00188d60(char *p)
{
    short r;
    unsigned short a = 5;
    unsigned short b = 9;
    unsigned short c = 0;

    if (!(*(volatile unsigned int *)(p + 0x49c) & 0x8000100)) {
        c = FUN_00171b30(FUN_00171ab0(*(int *)(p + 0xdc)), 1);
    }
    if (*(volatile unsigned int *)(p + 0x49c) & 0x8000100) return -1;
    if (*(unsigned int *)(p + 0x494) & 1) return -1;
    if (g_gameMode == 7) {
        if (((*(unsigned int *)(p + 0xdc) & 0xc) >> 2) == g_9e9720) {
            if (g_challenge.b00 < 2) return -1;
        }
    }
    if ((signed char)FUN_00188f90(p)) return -1;
    r = FUN_0018bc20((short *)p);
    if (r == 0) return -1;
    if (*(short *)(p + 2) > 0x260) return -1;
    if (!(*(unsigned char *)(p + 0x8c) & 2)) {
        a = 9;
        b = 5;
    }
    if (r == -1) {
        unsigned short t = a;
        a = b;
        b = t;
    }
    if (FUN_0018b570(p)) a = b;
    if (c != a) return -1;
    if ((signed char)FUN_00188f40(p, r)) {
        *(unsigned char *)(p + 0x8c) ^= 2;
    }
    return 0x24;
}
