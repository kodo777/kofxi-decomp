/* Forced include (-include) for every game unit in the port build (docs/PORT-DESIGN.md). Never seen by CodeWarrior.
   __int128: the EE's 128-bit integer (GS packet qwords). gcc's _BitInt(128) works on i386 under gnu99 (size 16); the attribute
   gives it the EE's 16-byte alignment so struct layouts match (checked: a member after an int lands at 16, a union is 16 bytes).
   It is a macro, not a typedef, so `unsigned __int128` keeps working. */
#ifndef PORT_PRELUDE_H
#define PORT_PRELUDE_H
#define __int128 _BitInt(128) __attribute__((aligned(16)))
#endif
