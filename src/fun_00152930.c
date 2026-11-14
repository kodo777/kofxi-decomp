#include "symbols.h"
#include "camera.h"

extern float math_fabsf(float x);

/* FUN_00152930 0x152930, 432 bytes */
void FUN_00152930(void)
{
    if (g_92f348 & 4) {
        if (g_92efe0 >= g_92efdf) {
            short a, b;
            g_92efe0 = 0;
            a = -g_92efe2;
            g_92efe2 = a;
            b = -g_92efe4;
            g_92efe4 = b;
            if (g_cam.viewTop >= g_stage.h - 512) {
                g_92efd8 = a;
                g_92efda = g_92efe4 + math_fabsf(b);
            } else {
                g_92efd8 = a;
                g_92efda = g_92efe4 - math_fabsf(b);
            }
        }
        g_92efe0 += 1;
        g_92efde += 1;
        if (g_92efde >= g_92efdd) {
            g_92f348 &= 0xFFFB;
            g_92efdc = 0;
        }
    } else {
        g_92efd8 = 0;
        g_92efda = 0;
        g_92efdc = 0;
    }
    g_92f348 &= 0xFFEF;
}
