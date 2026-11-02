/* NON-MATCHING best attempt: best 31.2%: target evaluates the 64-bit const (lui/ori/dsll32/dsll/or into s0) before calling FUN_00122ec8, ours calls it first and keeps const in arg regs; tried double literal, local double, long long const, long long locals */
#include "symbols.h"

extern long long FUN_00122ec8(void);
extern long long FUN_001229d8(long long a, long long b);
extern float dptofp(long long d);
extern void FUN_0011ab20(float f);

/* fun_0019f060 0x19F060, 96 bytes */
void FUN_0019f060(void)
{
    FUN_0011ab20(dptofp(FUN_001229d8(0x3F1921A180000000LL, FUN_00122ec8())));
}
