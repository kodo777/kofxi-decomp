#include "symbols.h"

extern unsigned char FUN_0018a160(void);
extern unsigned char FUN_0018bac0(void);

/* fun_0017a530 0x17A530, 96 bytes */
void FUN_0017a530(unsigned char *p)
{
    p[0xBD] = FUN_0018a160();
    if (p[0xBC] == 12) {
        p[0xBD] = FUN_0018bac0();
    } else {
        p[0xBD] = FUN_0018a160();
    }
}
