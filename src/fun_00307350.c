#include "symbols.h"

extern char s_4035b0[];
extern int g_1d11db8;

/* gfx_loadLogoImage 0x307350, 64 bytes */
/* desc: Loads the numbered LOGO data file into the still image buffer. */
void gfx_loadLogoImage(int a)
{
    char buf[256];
    FUN_001297c8(buf, s_4035b0, a);
    file_loadDataSync(buf, g_1d11db8);
}
