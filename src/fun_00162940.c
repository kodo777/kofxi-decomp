#include "symbols.h"

extern unsigned char *FUN_001559f0();
extern unsigned char *FUN_00189fe0();
extern void FUN_00153520();
extern void FUN_00173920();
extern void FUN_00193de0();

/* FUN_00162940 0x162940, 240 bytes */
void FUN_00162940(unsigned char *a0)
{
    unsigned char *t = FUN_001559f0();
    unsigned char *p;
    if (t[16] & 1) {
        FUN_00155ca0(a0);
    } else {
        p = *(unsigned char **)(a0 + 16);
        if (*(unsigned short *)(p + 614) == 0) {
            FUN_00155ca0(a0);
        } else {
            if ((*(unsigned int *)(FUN_00189fe0(*(int *)(p + 220)) + 624) & 0x3000) == 0) {
                *(unsigned short *)(p + 614) = *(unsigned short *)(p + 614) - 1;
                *(float *)(p + 4) = *(float *)(p + 4) - 0.001f;
            }
            p[686] = 0;
            p[726] = 0;
            p[766] = 0;
            FUN_00153520(p);
            FUN_00173920(p);
            if (t[16] & 2) {
                FUN_00193de0(p);
            }
        }
    }
}
