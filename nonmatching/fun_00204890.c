/* NON-MATCHING best attempt: best 93.4%: tail: target rebuilds &g_39a1d0 (lui/addiu v0, lhu 0/2(v0)) per call. Parked retry tried a static inline helper per call (ushort* param, or a local ptr inside the inline): addresses no longer CSE'd across calls but the offsets fold into %lo (91.4%); a volatile local ptr inside the inline gave 87.8%. Untried: g_39a1cc as Pos[2] array with &arr[1], non-inline macro with an index variable */
#include "symbols.h"
#include "menuctx.h"

/* FUN_00204890 0x204890, 304 bytes */
extern char *g_9eb7c8;
extern unsigned char D_3998A0[];
extern int g_399820[];
extern struct { unsigned short x, y; } g_39a1cc;
extern unsigned short g_39a1d0[];
extern char s_39a058[];
extern char s_39a100[];
extern void FUN_00204480(int a0, int a1, char *a2);
extern void FUN_00204510(void);

typedef struct { short a, b, c, d, e; } Q204890;

void FUN_00204890(void)
{
    int i;
    unsigned short *r0 = &g_39a1cc.x;
    int y = 40;
    int *p = g_399820;
    for (i = 0; i < 16; i++, y += 16) {
        if (*(unsigned short *)(g_9eb7c8 + (i + D_3998A0[g_menuCtx->f0] * 16) * 2) != 0xFFFF) {
            Q204890 q;
            q.a = 1;
            q.d = 0x100;
            q.b = 0;
            q.e = 0x10;
            q.c = y;
            FUN_00204480(*r0, *p, (char *)&q);
            p++;
        }
    }
    if (g_menuCtx->f18 != 0) {
        struct { unsigned short x, y; } *t = (void *)g_39a1d0;
        struct { unsigned short x, y; } *u = (void *)g_39a1d0;
        FUN_00204480(t->x, t->y, s_39a058);
        FUN_00204480(u->x - 32, u->y - 16, s_39a100);
    }
    FUN_00204510();
}
