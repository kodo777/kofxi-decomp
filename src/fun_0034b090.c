#include "symbols.h"

extern void FUN_001a48c0(int a);
extern void FUN_002099e0(void (*fn)(void), int a);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];
extern void FUN_0034b0d0(void);

/* FUN_0034b090 0x34B090, 64 bytes */
void FUN_0034b090(void)
{
    FUN_001a48c0(45);
    FUN_002099e0((void (*)(void))D_343FF0, 1);
    FUN_002099d0(FUN_0034b0d0);
}
