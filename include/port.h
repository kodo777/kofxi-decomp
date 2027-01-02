/* Port markers: places where the matched C is honest for the PS2 build but leans on what a MIPS register happens to hold,
   so a native build (the fnstat harness, a port) needs something the original lacks. Each macro is empty under the
   CodeWarrior build (__MWERKS__), so it cannot change the matched bytes; elsewhere it supplies the native behaviour.
   Every use has a comment saying what the PS2 does there (docs/PORT-STATCHECK.md 'Register pass-through').

     PORT_RETURN(x)  a final `return x;` for a function whose original returns whatever v0 held (an empty stub whose
                     caller reads the result). x is the value the PS2 ends up with in practice.
     PORT_FIX(...)   statements only the native build runs.
     PORT_ONLY(x)    an expression, argument or keyword only the native build has (empty under CodeWarrior), e.g.
                     `PORT_ONLY(return) f(a);` for a void function whose callers read the v0 that f left.
     PORT_TYPE(t)    a return type: void under CodeWarrior (the original is void and its callers read v0 anyway), t in
                     the native build.
     PORT_UNINIT(x)  the initializer of a local the original reads uninitialized on some path (`int v PORT_UNINIT(0);`):
                     x is what the PS2 has in that register there, or 0 for a path that cannot run. The census
                     (scripts/passthrough_census.py, kind uninit-local) fails --check on such a read without one.
     PORT_UNINIT_MEM(...)  statements giving stack memory (a local array or struct) the bytes the PS2 leaves there, for one
                     the original reads before anything wrote it (scripts/mipsdiff finds these: config/port_uninit.tsv, census
                     kind uninit-stack). The comment says where the values come from.
     PORT_VA_PTR(last)  the EE varargs pointer of a variadic function: under CodeWarrior the save-area expression the matched
                     code was written with; natively a pointer to the variable arguments copied into 8-byte slots like the EE's
                     save area (callees read it that way: FUN_0012e610's format walker, the fx_runCommand handler tables). The
                     native copy reads 16 int-sized arguments; a double passed through `...` is not supported (none found yet).
     PORT_DUAL_DECL(why)  marks a declaration given twice, `#ifdef __MWERKS__` (what the attempt was matched with) / `#else`
                     (what the port needs), with a call macro mapping one to the other: for an attempt whose score depends on a
                     declaration the port cannot use (census kind decl-order). Expands to nothing in both builds. TEMPORARY:
                     each use is listed in docs/PORT.md 'Temporary port arrangements' and goes when the function matches or
                     the definition is settled; the census skips a CodeWarrior-only declaration only in a file carrying it.
     PORT_REGW(t)    a parameter type t (long, long long) under CodeWarrior, int in the native build: for a definition whose
                     callers pass a 32-bit value through `int f();`, a 32-bit prototype or a function-pointer table (one 64-bit
                     register on the EE either way; two i686 stack slots in the port misread every later parameter). Only where
                     the function uses the low 32 bits (census kind decl-width, scripts/passthrough_census.py).
     PORT_DEAD(why)  a path the PS2 takes only after its state is already wrong (an operand outside the script format, a
                     value no table holds; a read through an undefined pointer just before), where what the PS2 would do
                     cannot be reproduced: the native build logs why (port_log, when linked) and traps, instead of going on
                     with a guessed value. The comment says what the PS2 has there and why the path cannot run on good data.
     port_regT0      native stand-in for t0 where an uninitialized local lives in it: set by the functions whose t0 on
                     return is read that way (each says so), read through PORT_UNINIT. Weak, so every unit may define it. */
#ifndef PORT_H
#define PORT_H
#define PORT_DUAL_DECL(why)
#ifdef __MWERKS__
#define PORT_RETURN(x)
#define PORT_FIX(...)
#define PORT_ONLY(x)
#define PORT_TYPE(t) void
#define PORT_UNINIT(x)
#define PORT_DEAD(why)
#define PORT_UNINIT_MEM(...)
#define PORT_REGW(t) t
#define PORT_VA_PTR(last) ((char *)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#else
#define PORT_RETURN(x) return (x);
#define PORT_FIX(...) __VA_ARGS__
#define PORT_ONLY(x) x
#define PORT_TYPE(t) t
#define PORT_UNINIT(x) = (x)
#define PORT_REGW(t) int
#define PORT_UNINIT_MEM(...) __VA_ARGS__
#include <stdarg.h>
char *port_va_slots(va_list v);   /* port/ps2rt: copies the arguments into the next of a ring of 8-byte-slot buffers */
#define PORT_VA_PTR(last) ({ va_list v_; va_start(v_, last); char *p_ = port_va_slots(v_); va_end(v_); p_; })
__attribute__((weak)) void *port_regT0;
__attribute__((weak)) void port_log(const char *fmt, ...);
#define PORT_DEAD(why) do { if (port_log) port_log("dead path reached: %s (%s:%d)", why, __FILE__, __LINE__); __builtin_trap(); } while (0)
#endif
#endif
