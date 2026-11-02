#include "symbols.h"

extern int FUN_0013e170(void);
extern int FUN_0013e1a0(void);
extern int FUN_0018dd20(int idx);

/* fun_0013f680 0x13F680, 96 bytes */
unsigned char FUN_0013f680(void)
{
    int a = FUN_0013e170();
    int b = FUN_0013e1a0();
    int p = FUN_0018dd20(5);
    if (p == 0) {
        return 0;
    } else {
        return *(unsigned char *)(p + (a + b * 8));
    }
}
