#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* fx_opPlaySe 0x1588B0, 48 bytes */
/* desc: Effect script op that plays the sound code built from its two script arguments. */
int fx_opPlaySe(char *a0, char *a1, short *a2)
{
    FUN_0014e3f0((a2[0] << 16) + a2[4], *(int *)(a1 + 16));
    return 0;
}
