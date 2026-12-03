#include "symbols.h"

/* snd_getStageSeFlag 0x14D2F0, 656 bytes */
/* desc: Looks up a per-stage 0/1 table entry for an index. */
int snd_getStageSeFlag(unsigned short idx)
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
