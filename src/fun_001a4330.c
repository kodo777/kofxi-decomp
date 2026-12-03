#include "symbols.h"
extern int FUN_0011c7a8(void);
extern void FUN_0011b970(int a);
extern int FUN_0011c658(void);

/* sys_waitDiscReady 0x1A4330, 64 bytes */
/* desc: Spins on library status calls until they report ready, during soft reset and scene system release. */
void sys_waitDiscReady(void)
{
    do {
        while (FUN_0011c7a8() == 0) {
        }
        FUN_0011b970(0);
    } while (FUN_0011c658() != 1);
}
