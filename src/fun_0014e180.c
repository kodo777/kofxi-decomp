#include "symbols.h"
int FUN_001b9370(int a);
void FUN_001ba088(int a, int b);
int FUN_001ba138(int a);
void FUN_001bb010(int a, int b);

extern int g_8fe4c0;

/* FUN_0014e180 0x14E180, 208 bytes */
void FUN_0014e180(int *arg0)
{
    char *p = (char *)arg0[4];
    if (FUN_001b9370(g_8fe4c0) == 3) {
        long v = FUN_001ba138(g_8fe4c0);
        FUN_001ba088(g_8fe4c0, v - 5);
        if (v < -800) {
            FUN_001bb010(g_8fe4c0, 1);
            task_destroy(arg0);
        }
    } else {
        p[32]++;
        if (p[32] > 60) {
            FUN_001bb010(g_8fe4c0, 1);
            task_destroy(arg0);
        }
    }
}
