#include "symbols.h"

extern void FUN_0018ce80(void);
extern void FUN_00153520(void *p);
extern void FUN_00193f30(void *p);
extern void FUN_00193f70(void *p);
extern void FUN_00193fb0(void *p);
extern void FUN_00194050(void *p);

/* fun_00186e10 0x186E10, 96 bytes */
void FUN_00186e10(char *p)
{
    if (*(unsigned int *)(p + 0xDC) & 0x300) {
        FUN_0018ce80();
    }
    FUN_00153520(p);
    FUN_00193f30(p);
    FUN_00193f70(p);
    FUN_00193fb0(p);
    FUN_00194050(p);
}
