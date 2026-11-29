#include "symbols.h"

/* stage_resetModelState 0x307B90, 208 bytes */
/* desc: Clears the stage model section globals and initialises its matrix. */
void stage_resetModelState(void)
{
    float v[4];

    g_1d34790 = 0;
    g_1d34788 = -1;
    g_1d34780 = -1;
    g_1d34748 = 0;
    g_1d34740 = -1;
    g_1d34738 = -1;
    g_1d34778 = 0;
    g_1d34770 = 0;
    g_1d34768 = 0;
    g_1d34760 = 0;
    g_1d34758 = 0;
    g_1d34750 = 0;
    g_1d34730 = 0;
    g_1d34728 = 0;
    g_1d34720 = 0;
    FUN_00103cc0(g_1d31e70);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    v[3] = 1.0f;
    FUN_00103a48(g_1d31e70, g_1d31e70, v);
}
