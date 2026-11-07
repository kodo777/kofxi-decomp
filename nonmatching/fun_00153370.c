/* NON-MATCHING best attempt: best 97.7%: only register allocation in head differs (n/idx/tbl in v1/a0/a1 vs a1/v1/a0) and return-0 in bnezl delay slot; tried early return, if/else, decl orders, int k vs short k */
#include "symbols.h"

extern unsigned short *FUN_00153340(int idx);
extern float FUN_0019f230(void);

/* FUN_00153370 0x153370, 176 bytes */
unsigned short FUN_00153370(int arg)
{
    unsigned short *p = FUN_00153340(0);
    unsigned short idx = arg;
    unsigned short n = p[0];
    unsigned short *tbl = p + 1;
    int i;
    int k;
    unsigned short v = 0;

    if (n >= idx) {
        tbl += idx * 4;
        k = (short)(int)(4.0f * FUN_0019f230());
        for (i = 0; i < 4; i++, k++) {
            v = tbl[k % 4];
            if (v != 0xffff) {
                break;
            }
        }
    }
    return v;
}
