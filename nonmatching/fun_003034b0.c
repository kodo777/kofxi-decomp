/* NON-MATCHING best attempt: best ~85%: soft-float double code (dpadd/dpmul/dpdiv/fptodp/dptofp); constants correct (7.93951, 139.915, 1653.922, 0.15, 182.0) but CW sinks the lui/ori constant builds after the fptodp call whereas target hoists them into s3 before it (4 saved regs vs 3); tried K+x vs x+K, double locals, explicit long-typed calls, constant locals */
#include "symbols.h"

extern long fptodp(float f);
extern long dpadd(long a, long b);
extern long dpmul(long a, long b);
extern long dpdiv(long a, long b);
extern float dptofp(long a);

/* FUN_003034b0 0x3034B0, 336 bytes */
void FUN_003034b0(float *a, float *b, float *c)
{
    long k1 = 0x401FC20EE8D10F52L;
    long k2 = 0x40617D47AE147AE1L;
    long k3 = 0x4099D7B020C49BA6L;
    long x;
    *a = dptofp(dpadd(k1, fptodp(*(float *)0x9E9790)));
    *b = dptofp(dpadd(k2, fptodp(*(float *)0x9E9794)));
    x = dpadd(k3, fptodp(*(float *)0x9E9798));
    *c = dptofp(dpadd(0x3FF0000000000000L,
                      dpdiv(dpmul(0x3FC3333333333333L, fptodp(dptofp(x))),
                            0x4066C00000000000L)));
}
