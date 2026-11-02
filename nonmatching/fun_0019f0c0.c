/* NON-MATCHING best attempt: best 42.9%: target builds 64-bit const into s0 (callee-saved) before calling FUN_00122ec8; ours calls it first. Tried long long const/locals, double literal with double prototypes (best). Same issue as sibling 0x19f060 */
#include "symbols.h"

extern double FUN_00122ec8(void);
extern double FUN_001229d8(double a, double b);
extern float dptofp(double d);
extern void FUN_0011ad70(float f);

void FUN_0019f0c0(void)
{
    FUN_0011ad70(dptofp(FUN_001229d8(0.000000000001, FUN_00122ec8())));
}
