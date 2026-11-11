/* NON-MATCHING best attempt: best 99.9%: only addu operand order (v0,v0,s0 vs ours v0,s0,v0) on second e[idx]+0x20 access; tried struct index, (int)e+idx*34, char* index, if/else flip (fixed) */
#include "symbols.h"

extern unsigned short FUN_001a3420(int, int, int);
extern unsigned char FUN_00342a40(void *, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(void *);
extern void FUN_00343700(void *, void *);
extern void FUN_002099d0(void *);
extern char D_3d6f10[];
extern char FUN_00349d20[];
extern char FUN_0034a090[];
extern char FUN_00347a30[];
extern char FUN_00349240[];
extern char FUN_00349ba0[];
extern int g_1dfbe88;
extern int g_1dfbe80;

/* FUN_00349a30 0x349A30, 368 bytes */
void FUN_00349a30(void)
{
    struct Ent34 *e;
    int pad;
    unsigned short a1;
    if (g_1dfbe88 == 1) {
        e = g_9bef90;
    } else {
        e = g_9bece0;
    }
    pad = FUN_001a3420(3, 2, 0) & 0xFFFF;
    g_1de4378 = FUN_00342a40(D_3d6f10, (unsigned char)g_1de4378, pad) & 0xFF;
    a1 = pad;
    if (a1 & 0x2000) {
        if (*(unsigned short *)&e[g_1de4378] == 0xFFFF) {
            FUN_0014e3f0(0x126, 0);
            FUN_00343700(FUN_00349d20, FUN_0034a090);
            g_1dfbe80 = g_1de4378;
            FUN_00343580(FUN_00347a30);
            return;
        }
        FUN_0014e3f0(0x126, 0);
        if (((unsigned char *)e)[g_1de4378 * 34 + 0x20] == 0) {
            g_1de4378 = g_1de4378 + 0x14;
        } else {
            g_1de4378 = g_1de4378 + 0x28;
        }
        FUN_002099d0(FUN_00349ba0);
    } else if (a1 & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        FUN_00343580(FUN_00349240);
    }
}
