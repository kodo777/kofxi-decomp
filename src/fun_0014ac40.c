#include "symbols.h"
extern void FUN_001b3f90(int);

/* snd_vsyncCallback 0x14AC40, 48 bytes */
/* desc: Interrupt callback installed by sound init that runs a sound library tick and re-enables interrupts. */
void snd_vsyncCallback(void)
{
    FUN_001b3f90(0);
    __asm__ __volatile__("sync\n ei\n");
}
