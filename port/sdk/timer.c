/* libtimer (the newer SDK's alarm/timer library, Timer 1 + INTC 10) on the host, from the MIPS. The port has no interrupts:
   the system time is derived from the frame count (deterministic), and the overflow counter the Timer 1 handler would keep
   is written from it whenever the time is read. */
#include "ps2rt.h"

typedef unsigned long long u64;
#define TIMER_WORK   0x36E118u      /* +0 overflow count (u64), +8 handler id, +12 (set elsewhere), +16 0, +20 alarm pool */
#define ALARM_POOL   0x1BED840u     /* 128 entries of 64 bytes, a free list through word 0 */
#define TIMER_INTC_ID 3             /* the AddIntcHandler2 id PCSX2's kernel handed out: 0x36E120 in the main-menu snapshot */
#define BUSCLK       147456000ull
#define W32(a) (*(volatile unsigned int *)(unsigned long)(a))

static int timer_shift;             /* GetTimerSystemTime's scale: T1_MODE clock source 0 -> 0, n -> 2 << n */

int FUN_001a7740(void);             /* port/sdk/pure/libtimer.c */

/* InitTimer(mode) (0x1A5908): clears the overflow count, builds the alarm pool's free list and the node list (0x1A7740),
   installs the Timer 1 handler and starts Timer 1 with clock source `mode` (overflow interrupt on). 0x81068001 if already
   initialised (handler id >= 0), 0x81069021 if no handler could be installed. */
int FUN_001a5908(int mode)
{
    int i;
    if ((int)W32(TIMER_WORK + 8) >= 0) return (int)0x81068001;
    *(u64 *)(unsigned long)TIMER_WORK = 0;
    W32(TIMER_WORK + 16) = 0;
    for (i = 0; i < 8192; i += 4) W32(ALARM_POOL + i) = 0;
    W32(TIMER_WORK + 20) = ALARM_POOL;
    for (i = 0; i < 127; i++) W32(ALARM_POOL + 64 * i) = ALARM_POOL + 64 * (i + 1);
    W32(ALARM_POOL + 8128) = 0;
    FUN_001a7740();
    W32(TIMER_WORK + 8) = TIMER_INTC_ID;
    timer_shift = (mode & 3) ? 2 << (mode & 3) : 0;
    return 0;
}

/* GetTimerSystemTime() (0x1A6A40): ((overflows << 16) | T1_COUNT) << shift, i.e. BUSCLK cycles for clock sources 1-3. Here: the
   time at the current frame (59.94 Hz), and the overflow count the handler would have reached. */
u64 FUN_001a6a40(void)
{
    u64 cycles = (u64)port_frames * BUSCLK * 1001 / 60000;
    u64 ticks = timer_shift ? cycles >> timer_shift : cycles;
    *(u64 *)(unsigned long)TIMER_WORK = ticks >> 16;
    return ticks << timer_shift;
}

/* __udivdi3 (0x1215E8, libgcc: __udivmoddi4 at 0x121600 without a remainder). The game's prototype passes the divisor as int;
   on the EE that register holds it sign-extended. */
long long FUN_001215e8(long long a, int b)
{
    return (long long)((u64)a / (u64)(long long)b);
}
