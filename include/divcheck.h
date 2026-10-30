/* CodeWarrior PS2: `#pragma divbyzerocheck on` makes every / and % by a non-constant emit the divide-by-zero trap `bnez d; div; break 0,7`
   (found in the compiler binary 2026-10-30; the original build had it on for the files listed in docs/GCC-UNITS.md). Include this before the function. */
#pragma divbyzerocheck on
