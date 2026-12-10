/* fnstat: forced include (-include) for compiling the decomp C with gcc -m32. The EE's 128-bit integer has no i386 equivalent; the
   headers only declare __int128 globals and pointers, so a 16-byte aligned struct keeps sizes and addresses. A function that does
   __int128 arithmetic will not compile and is out of scope for the prototype. */
typedef struct { unsigned int w[4]; } __attribute__((aligned(16))) fnstat_u128;
#define __int128 fnstat_u128
