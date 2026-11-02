#include "symbols.h"

extern int FUN_002fe770(void);
extern void FUN_002fe060(int, int);
extern void FUN_002fe0d0(int, void (*)(void));
extern void FUN_002ff230(void);

/* FUN_002ff640 0x2FF640, 80 bytes */
void FUN_002ff640(void)
{
    if (FUN_002fe770() > 0) {
        FUN_002fe060(14, 0);
    } else {
        FUN_002fe0d0(17, FUN_002ff230);
    }
}
