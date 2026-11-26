#define FUN_00155780 FUN_00155780_symbols_h
#include "symbols.h"
#include "scene.h"
#undef FUN_00155780

extern unsigned char g_9bd9d8;
extern void FUN_0019f740(int a);
extern void FUN_001307e0(int a, int b);
extern void FUN_0014e0e0(void);

static inline void FUN_00155780_body(unsigned char s)
{
    int bit;
    bit = 1 << s;
    g_9bdb10 |= (unsigned char)bit;
    g_9bdb08 |= (unsigned char)bit;
    g_9bdab8[s] = 1;
    g_9bdaf0 &= ~(bit | (bit << 2));
    g_sides[s].b0a = 1;
    g_sides[s].i44 = 0;
    g_sides[s].i48 = 0;
    g_sides[s].i4c = 0;
    g_sides[s].h14 = 0;
    g_9bb828[s] = 0xFF;
    g_9bb820[s] = 0xFF;
}

/* FUN_00155780 0x155780, 320 bytes */
void FUN_00155780(int side)
{
    FUN_0019f740((unsigned char)side);
    FUN_00155780_body(side);
    FUN_001307e0(0, 0);
    g_9bd9d8 = 0;
    FUN_0014e0e0();
}
