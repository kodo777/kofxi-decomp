/* NON-MATCHING best attempt: code matches 99.4% (648 bytes, all instrs identical, only reloc names differ) but image differs: CW emits each of the 9 local-array init templates as its own .data section aligned 16 (9,13,7,6,19,9,7,10,6 bytes -> 160 B) while original packs them 8-aligned (e3c0,e3d0,e3e0,e3e8,e3f0,e408,e418,e420,e430 -> 128 B), shifting all later data by 32. Tried unsigned char vs char, 1-D vs 2-D arrays; no alignment lever found. Arrays are plain 1-D, sizes 9,13,7,6,19,9,7,10,6; case 9/10 reuse t4 */
#include "symbols.h"

/* FUN_0014d2f0 0x14D2F0, 656 bytes */
int FUN_0014d2f0(unsigned short idx)
{
    char t0[9]  = { 0, 0, 0, 0, 0, 1, 1, 1, 1 };
    char t1[13] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1 };
    char t2[7]  = { 0, 0, 0, 0, 0, 1, 1 };
    char t3[6]  = { 0, 0, 0, 0, 0, 1 };
    char t4[19] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1 };
    char t5[9]  = { 0, 0, 0, 0, 0, 1, 1, 1, 1 };
    char t6[7]  = { 0, 0, 0, 0, 0, 1, 1 };
    char t7[10] = { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1 };
    char t8[6]  = { 0, 0, 0, 0, 0, 1 };
    unsigned char r;

    switch (g_stageId) {
    case 0: r = t0[idx]; break;
    case 1: r = t1[idx]; break;
    case 2: r = t2[idx]; break;
    case 3: r = t3[idx]; break;
    case 4: r = t4[idx]; break;
    case 5: r = t5[idx]; break;
    case 6: r = t6[idx]; break;
    case 7: r = t7[idx]; break;
    case 8: r = t8[idx]; break;
    case 9:
    case 10: r = t4[idx]; break;
    default: r = t0[idx]; break;
    }
    return r & 1;
}
