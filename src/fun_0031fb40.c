#include "symbols.h"
#include "camera.h"

/* FUN_0031fb40 0x31FB40, 64 bytes */
int FUN_0031fb40(int a)
{
    int d = a - g_cam.scrollY.v;
    if (d > 16) {
        d = 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}
