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
                     the native build. */
#ifndef PORT_H
#define PORT_H
#ifdef __MWERKS__
#define PORT_RETURN(x)
#define PORT_FIX(...)
#define PORT_ONLY(x)
#define PORT_TYPE(t) void
#else
#define PORT_RETURN(x) return (x);
#define PORT_FIX(...) __VA_ARGS__
#define PORT_ONLY(x) x
#define PORT_TYPE(t) t
#endif
#endif
