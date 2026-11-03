/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

extern int FUN_00128ef8(void);
extern void FUN_001543f0(int a);
extern void FUN_0014b510(char a);

/* fun_00154680 0x154680, 128 bytes */
void FUN_00154680(void)
{
    int r;
    do {
        if (g_92f35b == 1) {
            r = FUN_00128ef8() % 9;
        } else {
            r = FUN_00128ef8() % 17;
        }
    } while (r == g_92f340);
    FUN_001543f0(r);
    FUN_0014b510(g_92f340);
}
