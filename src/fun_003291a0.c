#include "symbols.h"

extern char s_3d1618[];
extern void debug_nameStub(char *s);

/* scene_GameOverRelease 0x3291A0, 48 bytes */
/* desc: Frees what the scene_GameOver director loaded. */
void scene_GameOverRelease(void)
{
    debug_nameStub(s_3d1618);
    file_freeExtraBlocks();
}
