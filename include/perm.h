/* PERM regions (docs/TOOLS.md 'PERM regions'): a parked attempt in nonmatching/ marks the statements the permuter may change
   with PERM_RANDOMIZE(...); everywhere else the permuter leaves the code alone. For every compiler that builds the attempt
   (CodeWarrior through fn.py/gap.sh, the port, fnstat) the mark is the identity. scripts/permute_setup.py preprocesses with
   -DPERM_KEEP, so the marks reach the permuter's base.c unexpanded; scripts/permport.py strips the marks and this include from
   a ported result. Never in src/: a matched unit carries no marks. */
#ifndef PERM_H
#define PERM_H
#ifndef PERM_KEEP
#define PERM_RANDOMIZE(...) __VA_ARGS__
#endif
#endif
