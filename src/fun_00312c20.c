#include "symbols.h"
#include "port.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

/* gfx_texSizeLog2 0x312C20, 144 bytes */
/* desc: Maps a power-of-two texture dimension to its size code and faults on unsupported sizes. */
int gfx_texSizeLog2(int a)
{
    if (a == 256) return 8;
    if (a == 128) return 7;
    if (a == 512) return 9;
    if (a == 64) return 6;
    if (a == 32) return 5;
    if (a == 16) return 4;
    if (a == 8) return 2;
    ((Unal *)0)->v = 1;   /* the PS2 takes an address error here and never returns */
    PORT_FIX(__builtin_trap();)
}
