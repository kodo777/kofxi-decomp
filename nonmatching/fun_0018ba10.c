/* NON-MATCHING best attempt: best 99.3%: int return/ret fixed daddiu->addiu; only diff left is arg1+1 going to a new reg (a2) instead of in place in a1, so member byte lands in a1 and bne operands flip. tried *arg1++, p=arg1+1, arg1[j] index (87.7%, worse), member==*p order */
#include "symbols.h"

/* FUN_0018ba10 0x18BA10, 176 bytes */
int FUN_0018ba10(int arg0, unsigned char *arg1)
{
    int ret = *arg1++;
    unsigned char i, j, found;
    unsigned char *p;

    found = 0;
    for (i = 0; i < 3; i++) {
        p = arg1;
        for (j = 0; j < 9; j++) {
            if (g_sides[arg0].member[i].m01 == *p++) {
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
