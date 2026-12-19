/* libtimer functions with no hardware access, portable C checked against the original with scripts/mipsdiff (see libgraph.c). */

/* (0x1A7740, called by InitTimer): the 64-entry free list of 16-byte nodes at 0x1BEF840 through word 0, head at 0x1BEFC40.
   Returns 0. */
int FUN_001a7740(void)
{
    unsigned int base = 0x1BEF840u;
    int i;
    *(unsigned int *)0x1BEFC40 = base;
    for (i = 63; i >= 0; i--) *(unsigned int *)(base + 16 * i) = base + 16 * (i + 1);
    *(unsigned int *)(base + 1008) = 0;
    return 0;
}
