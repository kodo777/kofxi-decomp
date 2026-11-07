/* NON-MATCHING best attempt: best 90.9%: same size; only schedule differs: ours loads g_1dedd80 earlier (before index math) and lui order of g_1dedd90/g_3d4068 swapped in first call. Tried char* arithmetic, Ent28 array, buf[]/struct, statement order swaps. FUN_00129f70 decl in symbols.h changed to unprototyped (4 args here) */
#include "symbols.h"

typedef struct { int a; int b; int pad[8]; } Ent28;
typedef struct { int a; int b; char name[8]; } Pkt;
extern Ent28 *g_3d4068;
extern char g_4050c0[];
extern void FUN_0034b300(void);

void FUN_00348af0(void)
{
    Pkt p;
    FUN_001272d8(&p, 0, 16);
    p.a = g_3d4068[g_1dedd90].b;
    p.b = g_1dedd80;
    FUN_00129f70(p.name, g_4050c0, g_1dedd90, g_3d4068);
    g_1dedd80 = g_3d4068[g_1dedd90].b;    FUN_0020fe58(g_1ddeab8, 12592, &p, 16);
    FUN_00347260((void *)FUN_0034b300);
}
