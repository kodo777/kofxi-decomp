#include "symbols.h"
extern void FUN_00100230(int, int, int, int);
extern void FUN_00100dc0(void *, int, int, int, int, int, int);
extern void FUN_001a77f0(void);

typedef struct { unsigned short x : 9; unsigned short y : 7; } Bf9;
extern unsigned char g_9e95d0;
extern Bf9 g_9be6c8, g_9be6f0, g_9be700, g_9be7f0;
extern char g_9be690[];

/* gfx_setInterlaceMode 0x1A1450, 208 bytes */
/* desc: Resets the display to 640x448 interlaced output, clears the flag byte and reinstalls the sound vsync callback; used when
 * progressive mode is reverted. */
void gfx_setInterlaceMode(void)
{
    FUN_00100230(0, 1, 2, 0);
    FUN_00100dc0(g_9be690, 0, 640, 448, 1, 48, 1);
    g_9be6c8.x = 0x8C;
    g_9be6f0.x = 0x8C;
    g_9be700.x = 0x118;
    g_9be7f0.x = 0x118;
    FUN_001a77f0();
    g_9e95d0 = 0;
    snd_installVsyncCallback();
}
