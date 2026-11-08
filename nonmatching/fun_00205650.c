/* NON-MATCHING best attempt: best 92.8%: only scheduling differs; target does lui g_9e9480/lbu cur before computing g_9bea26 base (ours hoists lui g_9bea26 early). Tried unsigned short cast*12, struct array, ushort[idx*6], shift form (worse). */
#include "symbols.h"
#include "menuctx.h"

typedef struct PadEnt { unsigned short btn; char pad[10]; } PadEnt;
extern PadEnt g_9bea26[];
#define g_9bea26_arr g_9bea26
extern void FUN_00203960(char *r, char *g, char *b, int idx, int base);
extern void FUN_00203ba0(int a, int b, int c, int d, int e);
extern unsigned char FUN_00342c10(unsigned char max, unsigned char cur, unsigned short buttons);
extern unsigned char FUN_00342ca0(unsigned char max, unsigned char cur, unsigned short buttons);
extern void FUN_00205250(void);

/* FUN_00205650 0x205650, 256 bytes */
void FUN_00205650(void)
{
    unsigned char r, g, b;
    FUN_00203960((char *)&r, (char *)&g, (char *)&b, g_menuCtx->f65, g_menuCtx->f64 + 1);
    r = FUN_00342c10(32, r, g_9bea26[g_9e9480].btn);
    g = FUN_00342ca0(32, g, g_9bea26[g_9e9480].btn);
    b = FUN_00342ca0(32, b, g_9bea26[g_9e9480].btn);
    FUN_00203ba0(r, g, b, g_menuCtx->f65, g_menuCtx->f64 + 1);
    FUN_00205250();
}
