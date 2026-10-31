/* NON-MATCHING best attempt: best 97.9%: arg1+1 lands in a2 (target in-place a1) so member byte is a1 not a2 and bne operand order flips; li 0xFF emits daddiu not addiu. tried hoisted Side*, decl order, *arg1++, arg1+=1 */
#include "symbols.h"

/* FUN_0018ba10 0x18BA10, 176 bytes */
unsigned char FUN_0018ba10(int arg0, unsigned char *arg1)
{
    unsigned char ret = arg1[0];
    unsigned char i, j, found;
    unsigned char *p;

    found = 0;
    for (i = 0; i < 3; i++) {
        p = arg1 + 1;
        for (j = 0; j < 9; j++) {
            if (*p++ == g_sides[arg0].member[i].m01) {
                found++;
                break;
            }
        }
    }
    if (found < 3) {
        ret = 0xFF;
    }
    return ret;
}
