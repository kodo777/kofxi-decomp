#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern void FUN_0034e0e0(void);

/* FUN_0034f620 0x34F620, 80 bytes */
void FUN_0034f620(void)
{
    if (FUN_001a3420(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0((void *)FUN_0034e0e0);
    }
}
