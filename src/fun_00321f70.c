#include "symbols.h"
extern int g_1dcf040;
extern signed char g_1dcf044;
extern int g_1dcf048;
extern signed char g_1dcf04c;
extern int g_1dcf050;
extern signed char g_1dcf054;
extern int g_1dcf01c;
extern int g_1dcf020;
unsigned short director_getBankBase(int i);
char *director_getCtrlSlot(int a, int b);
T_1dcd810 *director_getSpriteSlot(int a, int b);
void director_resetBanks(void);
void director_rewindToBankBase(void);

/* director_getBankBase 0x321F70, 32 bytes */
/* desc: Returns the per-bank base index from the g_1dcf028 table, used to offset into control and sprite slot arrays. */
unsigned short director_getBankBase(int i)
{
    return g_1dcf028[i].v;
}
/* director_getCtrlSlot 0x321F90, 80 bytes */
/* desc: Returns the 20-byte control slot entry at bank base of b plus index a. */
char *director_getCtrlSlot(int a, int b)
{
    unsigned short t = director_getBankBase(b);
    return &g_1dcc410[(t + a) * 20];
}
/* director_getSpriteSlot 0x321FE0, 80 bytes */
/* desc: Returns the sprite slot entry at bank base of b plus index a in g_1dcd810. */
T_1dcd810 *director_getSpriteSlot(int a, int b)
{
    unsigned short t = director_getBankBase(b);
    return &g_1dcd810[t + a];
}
/* director_resetBanks 0x322030, 336 bytes */
/* desc: Clears the director script entry table, bank memory pointers and per-bank slot base counters. */
void director_resetBanks(void)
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
/* director_rewindToBankBase 0x322180, 48 bytes */
/* desc: Resets the director entry count to the second slot of the per-bank base table when that base exceeds the following one. */
void director_rewindToBankBase(void)
{
    if (g_1dcf030 < g_1dcf02c) {
        g_1dcf010 = g_1dcf02c;
    }
}
