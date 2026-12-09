#include "symbols.h"
extern void FUN_001b1eb8(void);
extern void FUN_001e0b60(void);

/* snd_shutdown 0x14AC80, 48 bytes */
/* desc: Shuts down the ADX sound library (finish routines) before the network boot exits load another IOP/ELF image. */
void snd_shutdown(void)
{
    FUN_001e0b60();
    FUN_001b1eb8();
}
