#include "symbols.h"

typedef struct { int a; int b; short c; int d; short e; int f; } T_1dcd810;
extern T_1dcd810 g_1dcd810[256];
extern int g_1dcf040;
extern signed char g_1dcf044;
extern int g_1dcf048;
extern signed char g_1dcf04c;
extern int g_1dcf050;
extern signed char g_1dcf054;
extern int g_1dcf01c;
extern int g_1dcf020;

/* FUN_00322030 0x322030, 336 bytes */
void FUN_00322030(void)
{
    int i;
    T_1dcd810 *p;
    g_1dcf010 = 0;
    p = g_1dcd810;
    for (i = 0; i < 256; i++) {
        p[i].a = 0;
        p[i].f = 0;
        p[i].b = 0;
        p[i].d = 0;
        p[i].c = 0;
        p[i].e = 0;
    }
    g_1dcf040 = 0;
    g_1dcf044 = -1;
    *(int *)&g_1dcf028 = 0;
    *(int *)&g_1dcf018 = 0;
    g_1dcf048 = 0;
    g_1dcf04c = -1;
    g_1dcf02c = 0;
    g_1dcf01c = 0;
    g_1dcf050 = 0;
    g_1dcf054 = -1;
    g_1dcf030 = 0;
    g_1dcf020 = 0;
}
