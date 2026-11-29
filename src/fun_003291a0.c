#include "symbols.h"

extern char s_3d1618[];
extern void FUN_0019f300(char *s);

/* scene_GameOverRelease 0x3291A0, 48 bytes */
/* desc: Frees what the scene_GameOver director loaded. */
void scene_GameOverRelease(void)
{
    FUN_0019f300(s_3d1618);
    FUN_00322a70();
}
