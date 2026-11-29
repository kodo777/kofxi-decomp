#include "symbols.h"

extern short FUN_001857c0(unsigned char *p);
extern int side_countRemainingMembers(int c);
extern void FUN_001859e0(unsigned char *p, int i);
extern void FUN_001859f0(unsigned char *p, int i);

/* FUN_00185720 0x185720, 160 bytes */
void FUN_00185720(int *arg0)
{
    int i;
    unsigned char *p;
    int v;
    p = (unsigned char *)arg0[4];
    i = FUN_001857c0(p);
    if (i >= 0 && (v = side_countRemainingMembers(*p)) > 0) {
        if (v == g_sides[*p].b05) {
            FUN_001859f0(p, i);
        } else {
            FUN_001859e0(p, i);
        }
    }
}
