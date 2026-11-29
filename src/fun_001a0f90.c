#include "symbols.h"
extern void FUN_00100cd8(void *);
extern void FUN_001020a0(void *, int, int, int, int, int);
extern void FUN_00102280(void *, int, int, int, int, int, int, int, int, int, int);

typedef union {
    __int128 q;
    struct { unsigned short lo : 15; unsigned short hi : 1; } h;
    struct { unsigned char pad0; unsigned char b1 : 7; unsigned char b1h : 1; } b;
} U590;
typedef struct { unsigned char lo : 4; unsigned char hi : 4; } N4;
extern U590 g_9be590;
extern N4 g_9be597, g_9be598;
extern char g_9be5a0[], g_9be620[];
extern void FUN_0010cee0(int);
extern void FUN_00101150(int, int);

/* desc: Sets up the initial GS draw environment and clear packet at program start and sends it. */
void sys_initBootDrawEnv(void)
{
    FUN_001020a0(g_9be5a0, 0, 640, 448, 1, 48);
    FUN_00102280(g_9be620, 1, 1728, 1824, 640, 448, 0, 0, 0, 0, 0);
    g_9be590.q = 0;
    g_9be590.h.lo = 14;
    g_9be590.b.b1h = 1;
    g_9be597.hi = 1;
    g_9be598.lo = 14;
    FUN_0010cee0(0);
    FUN_00100cd8(&g_9be590);
    FUN_00101150(0, 0);
}
