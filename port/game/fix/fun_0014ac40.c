/* port: snd_vsyncCallback (0x14AC40); the original ends with `sync; ei` (re-enable interrupts after the handler), which the
   port's vsync dispatch (port/sdk) has no use for. */
#include "symbols.h"
extern void FUN_001b3f90(int);
void snd_vsyncCallback(void)
{
    FUN_001b3f90(0);
}
