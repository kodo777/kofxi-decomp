#include "symbols.h"

/* fx_releaseFlagsTask 0x1585D0, 80 bytes */
extern char *FUN_00189fe0(int a);
extern void FUN_00164b80(void *p);

void fx_releaseFlagsTask(int *obj)
{
    char *p = FUN_00189fe0(*(int *)(obj[4] + 220));
    if (*(unsigned int *)(p + 624) & 0x10) {
        *(unsigned char *)(p + 1436) &= 0xe7;
        FUN_00164b80(obj);
    }
}
