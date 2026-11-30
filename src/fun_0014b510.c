#include "symbols.h"

extern unsigned short g_3921f0[];
extern void FUN_0044f2c0(void);
extern void file_loadAfsSync(int, void (*)(void));

/* snd_loadStageBankSync 0x14B510, 48 bytes */
/* desc: Synchronously loads the AFS sound file listed for the given stage. */
void snd_loadStageBankSync(char a)
{
    file_loadAfsSync(g_3921f0[a], FUN_0044f2c0);
}
