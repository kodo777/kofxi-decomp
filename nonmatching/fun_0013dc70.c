/* NON-MATCHING best attempt: best 81.3%: target loads o->0xdc into a0 in bnezl delay slot (before r=0) and keeps early-return shape; ours schedules the 0xdc load after a->0x490 load. Tried inline expr, local f before/after r=0, if(o){} block (71%), r+=4 vs r=4 */
#include "symbols.h"

extern char *FUN_0018a010(int p);
extern int FUN_00183570(char *o, int v);

/* FUN_0013dc70 0x13DC70, 144 bytes */
int FUN_0013dc70(char *a)
{
    char *o = FUN_0018a010(*(int *)(a + 0xdc));
    int r;
    unsigned int f;
    if (o == 0) {
        return 0;
    }
    r = 0;
    f = *(unsigned int *)(o + 0xdc) & 0xc;
    if (*(unsigned int *)(a + 0x490) & 0x2000) {
        r += 4;
    }
    if (*(unsigned int *)(o + 0x490) & 0x2000) {
        r += 2;
    }
    if (FUN_00183570(a, f >> 2)) {
        r += 1;
    }
    return r;
}
