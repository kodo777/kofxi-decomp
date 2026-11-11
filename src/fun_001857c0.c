#include "symbols.h"

extern int FUN_00185970(char *p);
extern int FUN_001859c0(char *p);

/* FUN_001857c0 0x1857c0, 432 bytes */
int FUN_001857c0(unsigned char *a)
{
    int *m = g_sides[*a].memberPtr[g_sides[*a].b03];
    char *p = (char *)m[4];
    unsigned char s;
    unsigned char t;
    if (m == 0) {
        return -1;
    }
    if (p == 0) {
        return -1;
    }
    {
        if (*(unsigned int *)(p + 0x498) & 0x7f8000) {
        {
            unsigned char *q = (unsigned char *)&g_9e8af0 + *a * 12;
            if (*q != 0) {
                *q = 0;
            }
        }
        g_sides[*a].pad10[0] = 1;
        if (*(unsigned int *)(p + 0x498) & 0x150000) {
            g_sides[*a].pad10[0] = 2;
        }
        if (*(unsigned int *)(p + 0x498) & 0x600000) {
            g_sides[*a].pad10[0] = 3;
        }
        s = FUN_00185970(p);
        t = FUN_001859c0(p);
        *(unsigned int *)(p + 0x498) &= 0xff807fff;
        return (short)(s | t);
        }
        return -1;
    }
}
