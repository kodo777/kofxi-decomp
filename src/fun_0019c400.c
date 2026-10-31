#include "symbols.h"
#include "settings.h"

typedef struct { int a, b, c; } TblEnt366090;
extern TblEnt366090 g_366090[];   /* 0x366090 */

/* FUN_0019c400 0x19C400, 208 bytes */
int FUN_0019c400(unsigned char i)
{
    switch (g_settings.b07) {
    case 0: return g_366090[i].b;
    case 1: return g_366090[i].a;
    case 2: return g_366090[i].c;
    case 3: case 4: case 5: case 6:
    default: return g_366090[i].a;
    }
}
