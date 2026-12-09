/* NON-MATCHING best attempt: best 70.5%: plain (no volatile) |= chain gives the same 70.5% as all-volatile (CW reloads flags after each store anyway); a static inline setFlag(m) helper for the six ORs: same 70.5%; reading flags into a temp before the b0d store lets CW fold the OR chain (62.4%, 216 bytes). Target still holds 1 in t5 early and stores b0d after the SETF_1 lbu; ours stores b0d before it. Next: the permuter (register/schedule only) */
#include "symbols.h"

extern void opts_resetAllDefaults(void);

static inline void setFlag(unsigned char m)
{
    g_settings.flags |= m;
}

/* FUN_001549b0 0x1549B0, 256 bytes */
void FUN_001549b0(void)
{
    opts_resetAllDefaults();
    g_settings.b07 = 0;
    g_settings.optB = g_gameOpts.o2;
    g_settings.b08 = 0;
    g_settings.optA = g_gameOpts.o1;
    g_settings.b06 = 0;
    g_settings.b09 = 127;
    g_settings.b0a = 3;
    g_settings.b0b = 3;
    g_settings.flags = 0;
    setFlag(SETF_0);
    g_settings.b0d = 1;
    setFlag(SETF_1);
    setFlag(SETF_2);
    setFlag(SETF_3);
    setFlag(SETF_5);
    setFlag(SETF_4);
}
