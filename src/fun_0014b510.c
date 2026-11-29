#include "symbols.h"

extern unsigned short g_3921f0[];
extern void FUN_0044f2c0(void);
extern void file_loadAfsSync(int, void (*)(void));

/* FUN_0014b510 0x14B510, 48 bytes */
void FUN_0014b510(char a)
{
    file_loadAfsSync(g_3921f0[a], FUN_0044f2c0);
}
