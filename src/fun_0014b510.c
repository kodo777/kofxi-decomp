#include "symbols.h"

extern unsigned short g_3921f0[];

/* snd_loadStageBankSync 0x14B510, 48 bytes */
/* desc: Synchronously loads the AFS sound file listed for the given stage. */
void snd_loadStageBankSync(char a)
{
    file_loadAfsSync(g_3921f0[a], g_44f2c0);
}
