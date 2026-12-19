/* Host side of the code scripts/recomp.py generates (docs/PORT.md 'Recompiled library functions'). */
#ifndef RECOMP_RT_H
#define RECOMP_RT_H
/* EE address -> host pointer: the arena is mapped at the PS2 addresses; the uncached (0x2xxxxxxx) and accelerated (0x3xxxxxxx)
   mirrors fold onto RAM. Recompiled functions are pure: no hardware register is ever addressed. */
static inline void *EA(unsigned int a)
{
    unsigned int t = a >> 28;
    if (t == 2 || t == 3) a &= 0x0FFFFFFFu;
    return (void *)(unsigned long)a;
}
/* EE frames: a 64 KB stack at the top of RAM (0x01FF0000-0x02000000; the host malloc stops below it). Each entry from host or
   game code takes its frame below the current one, so recompiled -> host -> recompiled nesting works. */
extern unsigned int port_ee_sp;
#define EE_FRAME_ENTER(c) unsigned int saved_sp_ = port_ee_sp; \
    { int i_; for (i_ = 0; i_ < 32; i_++) (c)->r[i_] = (c)->rh[i_] = 0; } \
    port_ee_sp -= 0x1000; if (port_ee_sp < 0x01FF0000u) port_recomp_overflow(); (c)->r[29] = port_ee_sp + 0xF00
#define EE_FRAME_LEAVE(c) port_ee_sp = saved_sp_
void port_recomp_break(unsigned int pc);     /* a MIPS `break` (division by zero trap, assertions): trap report, exit 3 */
void port_recomp_overflow(void);
#endif
