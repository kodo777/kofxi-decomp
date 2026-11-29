#include "symbols.h"

extern void FUN_0018ce80(void);
extern void FUN_00193fb0(void *p);
extern void FUN_00194050(void *p);

/* fun_00186e10 0x186E10, 96 bytes */
void FUN_00186e10(Actor *p)
{
    if (p->id & 0x300) {
        FUN_0018ce80();
    }
    FUN_00153520(((char *)p));
    FUN_00193f30((Actor *)(((char *)p)));
    FUN_00193f70((Actor *)(((char *)p)));
    FUN_00193fb0(((char *)p));
    FUN_00194050(((char *)p));
}
