#include "symbols.h"

extern unsigned short *FUN_0018d700(void);
extern int FUN_001659a0(int idx);
extern int FUN_001659e0(int idx);
extern int FUN_00167380(int a, void *b, int c, int d);

/* FUN_001672c0 0x1672C0, 192 bytes */
int FUN_001672c0(int arg0, int arg1)
{
    unsigned short *p;
    int f;
    int r;

    p = FUN_0018d700();
    if (p == 0) {
        r = 0;
    } else if (*p <= arg1) {
        r = 0;
    } else {
        f = FUN_001659a0(arg1);
        if (f & 1) {
            r = f & 2;
        } else if (FUN_00167380(arg0, (char *)p + (unsigned short)((unsigned int)p[arg1 + 1] >> 1) * 2, 0, 0) != 0) {
            FUN_001659e0(arg1);
            r = 1;
        } else {
            r = 0;
        }
    }
    return r;
}
