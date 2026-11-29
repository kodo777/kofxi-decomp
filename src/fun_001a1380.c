#include "symbols.h"
extern void FUN_00100230(int, int, int, int);
extern void FUN_00100dc0(void *, int, int, int, int, int, int);
extern void FUN_001a77f0(void);

typedef struct { unsigned short x : 9; unsigned short y : 7; } Bf9;
extern unsigned char g_9e95d0;
extern Bf9 g_9be6c8, g_9be6f0, g_9be700, g_9be7f0;
extern char g_9be690[];

/* gfx_setProgressiveMode 0x1A1380, 208 bytes */
/* desc: Resets the GS to progressive video mode and rebuilds the display buffers; called from the progressive-scan prompt and the
 * progressive boot argument. */
void gfx_setProgressiveMode(void)
{
    FUN_00100230(0, 0, 80, 1);
    FUN_00100dc0(g_9be690, 0, 640, 448, 2, 48, 1);
    g_9be6c8.x = 0x8C;
    g_9be6f0.x = 0x8C;
    g_9be700.x = 0x118;
    g_9be7f0.x = 0x118;
    FUN_001a77f0();
    g_9e95d0 = 1;
    snd_installVsyncCallback();
}
