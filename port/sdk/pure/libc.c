/* newlib functions with no hardware access, portable C checked against the original with scripts/mipsdiff (see libgraph.c). */

/* srand / rand: newlib's 64-bit LCG; the state is _impure_ptr->_rand_next (the reent struct whose address is at 0x35BDE8,
   offset 168, an unsigned 64-bit word). rand returns bits 32-62 of the new state. */
#define RAND_NEXT ((unsigned long long *)(*(unsigned int *)0x35BDE8 + 168))
void FUN_00128ee0(unsigned int seed) { *RAND_NEXT = seed; }
int FUN_00128ef8(void)
{
    *RAND_NEXT = *RAND_NEXT * 6364136223846793005ull + 1;
    return (int)((*RAND_NEXT >> 32) & 0x7FFFFFFF);
}
