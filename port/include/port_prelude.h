/* Forced include (-include) for every game unit in the port build (docs/PORT-DESIGN.md). Never seen by CodeWarrior.
   __int128: the EE's 128-bit integer (GS packet qwords). gcc's _BitInt(128) works on i386 under gnu99 (size 16); the typedefs
   give it the EE's 16-byte alignment so struct layouts match (a member after an int lands at 16, a union is 16 bytes).
   The alignment is on the type, not the declarator: until 2026-12-24 the macro carried the attribute, so `__int128 *b4;` made
   the pointer member itself 16-aligned (0x308B70's node array: 0xE0 entries instead of 0xC0, node 0's packet pointers written
   over entry 1, the menu trap at frame 3404). `unsigned __int128` becomes `unsigned port_i128` here, and port/Makefile's
   LONGFIX rewrites that to port_u128 after preprocessing. */
#ifndef PORT_PRELUDE_H
#define PORT_PRELUDE_H
typedef _BitInt(128) port_i128 __attribute__((aligned(16)));
typedef unsigned _BitInt(128) port_u128 __attribute__((aligned(16)));
#define __int128 port_i128
/* g_1000a000: game C that matches only through the symbol spelling of D2_CHCR (include/ee_hw.h; 9 units, every use a read
   `while (g_1000a000 & 0x100)`) reads it through the platform layer here instead of a fault at 0x1000A000. The macro also
   turns symbols.h's `extern volatile unsigned int g_1000a000;` into a declaration of the accessor. */
volatile unsigned int *port_hw_d2_chcr(void);
#define g_1000a000 (*port_hw_d2_chcr())
#endif
