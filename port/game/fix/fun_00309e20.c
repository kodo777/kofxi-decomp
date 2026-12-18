/* port: stage_copyIndexedVerts32 (0x309E20), hand asm: for each of n triangles, the quadwords at base + idx[0..2] go to the
   vertex slots at dst + 16/48/80; dst advances 96 bytes, idx 3 entries. The loop is a do-while on n (n = 0 runs 2^32 times on
   the PS2 as well). */
#include "symbols.h"
void stage_copyIndexedVerts32(char *dst, char *base, unsigned short *idx, int n)
{
    do {
        *(__int128 *)(dst + 16) = *(__int128 *)(base + idx[0]);
        *(__int128 *)(dst + 48) = *(__int128 *)(base + idx[1]);
        *(__int128 *)(dst + 80) = *(__int128 *)(base + idx[2]);
        dst += 96;
        idx += 3;
    } while (--n != 0);
}
