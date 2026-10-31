/* NON-MATCHING best attempt: best 85.6%: do-while loop with p[0x24] test; target uses bnezl with i++ in delay slot + b exit (while-shaped, guard slt not duplicated); while form gives 79.4%, for form 55% */
#include "symbols.h"

/* FUN_00163080 0x163080, 128 bytes */
int FUN_00163080(unsigned int a)
{
    unsigned char side = (a & 0xc) >> 2;
    int i = (unsigned char)(((a & 0x30) >> 4) * 2);
    int end = i + 2;
    int *p;
    if (i < end) {
        p = (int *)&g_sides[(unsigned char)side] + i;
        while (i < end) {
            if (p[0x24] == 0)
                break;
            i++;
            p++;
        }
    }
    return i;
}
