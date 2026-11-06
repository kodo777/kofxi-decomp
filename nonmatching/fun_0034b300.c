/* NON-MATCHING best attempt: best 50.2%: target keeps &g_1dedddc0 in s0 across the call (32-byte frame, sq s0); ours folds the base into lui/addiu and uses a 16-byte frame. Tried int* /char* /struct locals, register, volatile global; none forced s0. */
#include "symbols.h"

typedef struct { int pad[3]; char name[64]; int val; } S1dedddc0;
extern char g_3d4420[];
extern int g_3d4520;
extern volatile S1dedddc0 g_1dedddc0;
extern void FUN_0034e010(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_0034b300 0x34B300, 80 bytes */
void FUN_0034b300(void)
{
    FUN_00129f70(g_3d4420, (int)g_1dedddc0.name);
    g_3d4520 = g_1dedddc0.val;
    FUN_002099d0(FUN_0034e010);
}
