/* NON-MATCHING best attempt: best 92.8%: early-return form (p==0 return0; !(arg1<*p) return0; f&1 return f&2) gave 192 bytes vs 184; branch layout/slt at-vs-v0 and final beqzl differ; tried nested/else/|| variants */
#include "symbols.h"

extern unsigned short *FUN_0018d700(void);
extern int FUN_001659a0(int idx);
extern int FUN_001659e0(int idx);
extern int FUN_00167380(int a, void *b, int c, int d);

/* FUN_001672c0 0x1672C0, 192 bytes */
int FUN_001672c0(int arg0, int arg1)
{
    unsigned short *p;
    int f;

    p = FUN_0018d700();
    if (p != 0) {
        if (!(arg1 < (int)*p)) {
            return 0;
        }
        f = FUN_001659a0(arg1);
        if (!(f & 1)) {
            if (FUN_00167380(arg0, (char *)p + (unsigned short)((unsigned int)p[arg1 + 1] >> 1) * 2, 0, 0) == 0) {
                return 0;
            }
            FUN_001659e0(arg1);
            return 1;
        }
        return f & 2;
    }
    return 0;
}
