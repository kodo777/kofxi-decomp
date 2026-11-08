/* NON-MATCHING best attempt: best 70.4%: volatile scalar stores give right instruction set but scheduler hoists li 1 / lui and register assignment differ; struct members 68%, plain scalars merge loads (49.9%) */
#include "symbols.h"

extern void FUN_00336d50(void);
extern unsigned char g_92f35f;
extern unsigned char g_92f361;
extern unsigned char g_92f362;
extern unsigned char g_92f363;
extern unsigned char g_92f365;

#define V(x) (*(volatile unsigned char *)&(x))

/* FUN_001549b0 0x1549B0, 256 bytes */
void FUN_001549b0(void)
{
    FUN_00336d50();
    V(g_92f35f) = 0;
    V(g_settings.optB) = g_gameOpts.o2;
    V(g_92f360) = 0;
    V(g_settings.optA) = g_gameOpts.o1;
    V(g_92f35e) = 0;
    V(g_92f361) = 127;
    V(g_92f362) = 3;
    V(g_92f363) = 3;
    V(g_92f364) = 0;
    V(g_92f364) |= SETF_0;
    V(g_92f365) = 1;
    V(g_92f364) |= SETF_1;
    V(g_92f364) |= SETF_2;
    V(g_92f364) |= SETF_3;
    V(g_92f364) |= SETF_5;
    V(g_92f364) |= SETF_4;
}
