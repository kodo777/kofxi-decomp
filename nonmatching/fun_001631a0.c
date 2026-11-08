/* NON-MATCHING best attempt: best 93.0%: only delay-slot scheduling of jal FUN_0012f9c0 differs (target lbu a1,jal,lw a0 in delay; ours lw a0,jal,lbu delay). Tried locals order, typed prototype, temps for state/ptr */
#include "symbols.h"

extern unsigned char D_361DF0[];
extern unsigned char *FUN_00163290();
extern float FUN_0012f9c0(int, int);
/* FUN_001631a0 0x1631A0, 240 bytes */
void FUN_001631a0(unsigned char *a0)
{
    int i;
    unsigned char *p = *(unsigned char **)(a0 + 16);
    int off = 0;
    unsigned char *r;
    for (i = 0; i < 2; i++, off += 2) {
        if ((D_361DF0 + *(unsigned short *)(p + 234) * 4)[off] != 255) {
            r = FUN_00163290(a0, (D_361DF0 + *(unsigned short *)(p + 234) * 4)[off], 0, 0);
            if (r != 0) {
                p = *(unsigned char **)(r + 16);
                *(unsigned short *)(p + 240) = 0;
                if ((D_361DF0 + *(unsigned short *)(p + 234) * 4)[off + 1] != 0) {
                    p[8] = 1;
                } else {
                    p[8] = 2;
                }
                *(float *)(p + 4) = FUN_0012f9c0(*(int *)(p + 220), p[8]);
            }
        }
    }
}
