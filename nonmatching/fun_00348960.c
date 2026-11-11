/* NON-MATCHING best attempt: best 93.9%: only load scheduling at entry (name/g_1dedd90/g_3d4068 order) and beqzl delay-slot fill for the 0x4000/0x2000 pad tests differ; tried unsigned short vs int pad, ternary vs if for name, cur temp, inline arg */
#include "symbols.h"

struct Ent348 { int a; char pad[0x24]; };
struct Root348 { char pad[0xC8]; int unkC8; };

extern struct Root348 *g_3d4068;
extern int FUN_001a3420(int, int, int);
extern int FUN_00342a40(void *, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(void *);
extern char D_3D58D0[];
extern char D_3D5900[];
extern void FUN_0034b120(void);
extern void FUN_00348d40(void);
extern void FUN_0034b3e0(void);
extern void FUN_0034cd10(void);
extern void FUN_00348af0(void);

/* FUN_00348960 0x348960, 400 bytes */
void FUN_00348960(void)
{
    int pad = FUN_001a3420(3, 2, 0) & 0xFFFF;
    char *name = D_3D58D0;
    int sel;
    int cur = g_1dedd90 + 4;
    if (g_3d4068->unkC8 != 0) name = D_3D5900;
    sel = (unsigned char)FUN_00342a40(name, cur & 0xFF, pad) - 4;
    g_1dedd90 = sel;
    if ((unsigned short)pad & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        FUN_00343580((void *)FUN_0034b120);
        return;
    }
    if ((unsigned short)pad & 0x2000) {
        if (sel < 0) {
            FUN_0014e3f0(0x126, 0);
            if (g_1dedd90 == -4) FUN_00343580((void *)FUN_00348d40);
            if (g_1dedd90 == -3) FUN_00343580((void *)FUN_0034b3e0);
            if (g_1dedd90 == -2) FUN_00343580((void *)FUN_0034cd10);
            if (g_1dedd90 == -1) FUN_00343580((void *)FUN_0034b120);
        } else if (((struct Ent348 *)g_3d4068)[sel].a != 0) {
            FUN_0014e3f0(0x126, 0);
            FUN_00343580((void *)FUN_00348af0);
        }
    }
}
