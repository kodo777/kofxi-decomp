#include "symbols.h"

extern void FUN_0016b500(void *p);
extern void FUN_0017ec50(unsigned char *p);
extern void FUN_00141b90(void *p);

/* FUN_00170970 0x170970, 96 bytes */
void FUN_00170970(unsigned char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);
    FUN_0016b500(p);
    *(unsigned int *)(p + 0x48c) &= 0x80800000;
    *(unsigned short *)(p + 0x4fe) = 0;
    *(unsigned short *)(p + 0x500) = 0;
    *(unsigned int *)(p + 0x270) &= 0x600;
    FUN_0017ec50(p);
    FUN_00141b90(p);
}
