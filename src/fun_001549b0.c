#include "symbols.h"

extern void opts_resetAllDefaults(void);

/* FUN_001549b0 0x1549B0, 256 bytes */
void FUN_001549b0(void)
{
    opts_resetAllDefaults();
    g_settings.optB = g_gameOpts.o2;
    g_settings.optA = g_gameOpts.o1;
    g_settings.b06 = 0;
    g_settings.b07 = 0;
    g_settings.b08 = 0;
    g_settings.b09 = 127;
    g_settings.b0a = 3;
    g_settings.b0b = 3;
    g_settings.flags = 0;
    g_settings.flags |= SETF_0;
    g_settings.flags |= SETF_1;
    g_settings.flags |= SETF_2;
    g_settings.flags |= SETF_3;
    g_settings.flags |= SETF_5;
    g_settings.flags |= SETF_4;
    g_settings.b0d = 1;
}
