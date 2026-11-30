#include "symbols.h"

extern short side_takeShiftRequest(unsigned char *p);
extern int side_countRemainingMembers(int c);
extern void side_startShiftShortHanded(unsigned char *p, int i);
extern void FUN_001859f0(unsigned char *p, int i);

/* side_checkShiftRequest 0x185720, 160 bytes */
/* desc: Takes a pending member shift request and performs it according to how many members remain. */
void side_checkShiftRequest(int *arg0)
{
    int i;
    unsigned char *p;
    int v;
    p = (unsigned char *)arg0[4];
    i = side_takeShiftRequest(p);
    if (i >= 0 && (v = side_countRemainingMembers(*p)) > 0) {
        if (v == g_sides[*p].b05) {
            FUN_001859f0(p, i);
        } else {
            side_startShiftShortHanded(p, i);
        }
    }
}
