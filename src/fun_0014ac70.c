#include "symbols.h"
extern void FUN_00102000(void *);
extern char snd_vsyncCallback[];

/* snd_installVsyncCallback 0x14AC70, 16 bytes */
/* desc: Installs the sound interrupt callback again after the display is set up. */
void snd_installVsyncCallback(void)
{
    FUN_00102000(snd_vsyncCallback);
}
