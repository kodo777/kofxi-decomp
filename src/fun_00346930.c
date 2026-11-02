#include "symbols.h"

extern void FUN_001a48c0(int);
extern void FUN_002099e0(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];
extern void FUN_00346970(void);

/* FUN_00346930 0x346930, 64 bytes */
void FUN_00346930(void)
{
    FUN_001a48c0(0x49);
    FUN_002099e0(D_343FF0, 1);
    FUN_002099d0(FUN_00346970);
}
