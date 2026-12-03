#include "symbols.h"

extern int g_1d339a0[32];
extern char g_1d32da0[];
extern char g_1d321a0[];
extern void FUN_001017f0(char *, int);
extern void FUN_00101150(int, int);
extern void FUN_0010cee0(int);

/* stage_uploadAnimTextures 0x3098C0, 352 bytes */
/* desc: Once per frame, uploads the textures of the first seven slots according to each slot's state byte (8 or 4). */
void stage_uploadAnimTextures(void)
{
    int i;
    for (i = 0; i < 7; i++) {
        unsigned char t = g_1d33ba0[i];
        if (t == 8) {
            if (g_1d339a0[i] != 0) {
                FUN_0010cee0(0);
                FUN_001017f0(g_1d32da0 + i * 0x60, g_1d339a0[i]);
                FUN_00101150(0, 0);
                FUN_001017f0(g_1d321a0 + i * 0x60, g_1d33aa0[i]);
            } else {
                FUN_0010cee0(0);
                FUN_001017f0(g_1d32da0 + i * 0x60, g_1d33b20[i]);
                FUN_00101150(0, 0);
                FUN_001017f0(g_1d321a0 + i * 0x60, g_1d33aa0[i]);
            }
        } else if (t == 4) {
            FUN_0010cee0(0);
            FUN_001017f0(g_1d32da0 + i * 0x60, g_1d33b20[i]);
            FUN_00101150(0, 0);
            FUN_001017f0(g_1d321a0 + i * 0x60, g_1d33aa0[i]);
        }
    }
}
