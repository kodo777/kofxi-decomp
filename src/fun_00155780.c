#define side_join FUN_00155780_symbols_h
#include "symbols.h"
#include "scene.h"
#undef side_join

extern unsigned char g_9bd9d8;
extern void side_onJoinStub(int a);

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

/* side_join 0x155780, 320 bytes */
/* desc: Marks a side as joined and active, resets its per-side state and plays the join sound. */
void side_join(int side)
{
    side_onJoinStub((unsigned char)side);
    FUN_00155780_body(side);
    scene_setRankingPages(0, 0);
    g_9bd9d8 = 0;
    snd_playJoinSe();
}
