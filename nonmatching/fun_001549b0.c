/* NON-MATCHING best attempt: best 70.5%: parked 2026-12-14 (group E rule): the b0d=1 store has no dependence on the flags chain in ours (different struct members never alias), so it always fills the first free load-delay slot (after the SETF_0 lbu) whatever its source position: after setFlag(SETF_1) 69.2%, volatile temp read of flags / b0d=1 / volatile write f|SETF_1 also 69.2% (volatile load does not order a non-volatile store). Target puts sb b0d in the SETF_1 lbu delay slot and hoists li t5,1 early, as if the b0d store had a WAR dependence on the second flags load but none on its store; rule part broken: memory ('different named globals never alias' is too free here) - ours lacks the one load->store edge. Next: b0d written through a pointer/alias that may-alias flags only on loads, or the permuter */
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
