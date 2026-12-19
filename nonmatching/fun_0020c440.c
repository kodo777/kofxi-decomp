/* NON-MATCHING best attempt: best 81.3% (was 76.9%): replacing opt_propagation off with opt_foldconstants off + opt_dead_assignments off improves the prologue schedule/registers from 76.5 to 81.3% (same 260 bytes); remaining prologue ordering (lw g/b--/li sz), a2/a3/at colours and a-reg args vs target t-regs. */
/* NON-MATCHING best attempt: best 76.9% (pragma opt_propagation off version, 76.5% measured now). Parked 2026-12-14 (3 tries): g in a local loaded first (g=g_9eb7e8; sz; off; b--; p=g+off; p+=b*K) 66.0%; (b-1)*0x20400 inline without b-- 73.1%. Rule break: target issues lw g_9eb7e8 before lui 0x4/b--/sll chain although the b*0x20400 chain (addiu,sll,addu,sll,addu) is taller, so rule 3 (height) should pick b-- first as ours does; target behaves as if the multiply were still one op (not yet strength-reduced) at scheduling time, or the load latency counts more. Untried: opt_foldconstants off, a*4 index local, opt_strength_reduction off, b*0x20400 via explicit (b<<7)+b<<10 shifts. */
#include "symbols.h"

extern char g_1c0a390[];
extern char g_1c0a3f0[];
extern char *g_9eb7e8;
extern short g_39a850[][2];
extern short g_39a860[][2];
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

#pragma push
#pragma opt_foldconstants off
#pragma opt_dead_assignments off
/* FUN_0020c440 0x20C440, 272 bytes */
void FUN_0020c440(int a, int b)
{
    char *p;
    int sz;
    int off;
    if (b != 0) {
        sz = 16;
        off = 0x4B400;
        b--;
        p = g_9eb7e8 + off;
        p += b * 0x20400;
        FUN_001014c8(g_1c0a390, g_39a860[a][0], 1, 0, 0, 0, sz, sz);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a390, p);
        FUN_00101150(0, 0);
        FUN_001014c8(g_1c0a3f0, g_39a850[a][0], 4, 19, 0, 0, 256, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a3f0, p + 0x400);
        FUN_00101150(0, 0);
    }
}
#pragma pop
