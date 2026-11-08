#include "symbols.h"

extern char g_9e94a0;
extern char *g_3d4060;
extern char s_9e9550[];
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_0020d6c0(void *a, void *b);
extern void FUN_00347dd0(void);

void FUN_00348250(void) {
    struct { int sp10; char sp14[32]; } s;

    g_9e94a0 = 0;
    FUN_001272d8(&s, 0, 0x24);
    FUN_00127120(g_1dedda0, g_3d4060 + g_1de4378 * 0x60, 0x20);
    FUN_00127120(s_9e9550, g_3d4060 + g_1de4378 * 0x60 + 0x20, 0x20);
    FUN_0020d6c0(s_9e9510, s_9e9550);
    s.sp10 = g_1de4378 + 1;
    FUN_00129f70(s.sp14, s_9e9550);
    FUN_0020fe58(g_1ddeab8, 0x4220, &s, 0x24);
    FUN_00347260(FUN_00347dd0);
}
