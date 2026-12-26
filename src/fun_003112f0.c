/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_setStringColor gfx_setStringColor_shared_h
#define gfx_drawStringf gfx_drawStringf_shared_h
#define g_9bdb10 g_9bdb10_shared_h
#define g_gameMode g_gameMode_shared_h
#define net_getLobbyType net_getLobbyType_shared_h
#include "symbols.h"
#include "challenge.h"
#undef gfx_setStringColor
#undef gfx_drawStringf
#undef g_9bdb10
#undef g_gameMode
#undef net_getLobbyType

extern char g_9bd9f8;
void FUN_003112f0(void);
void gfx_setStringColor(int a);
int gfx_drawStringf(int x, ...);
extern unsigned char g_9bdb10;
extern unsigned char g_gameMode;
int net_getLobbyType(void);

extern char s_403730[];
extern char s_403740[];
extern char s_403750[];
extern char s_403760[];

/* FUN_003112f0 0x3112F0, 480 bytes */
/* desc: Mode line of the HUD (not while both g_9bdb10 bits are set): "NEOGEO nn" (network lobby, mode 13); in challenge mode (7)
 * the time as m'ss"cc (b08 set, from the float at w04) or the count w24/b09; "STAGE nn" when g_9bdb10 has bit 1 or 2 alone. */
void FUN_003112f0(void)
{
    float f;
    int n;
    int c;

    if ((g_9bdb10 & 3) != 3) {
        if (g_gameMode == 13) {
            gfx_setStringColor(-1);
            gfx_drawStringf(15, 28, 15.5, 12, s_403730, net_getLobbyType() + 1);
        } else if (g_gameMode == 6 || g_gameMode == 14) {
        } else if (g_gameMode == 7) {
            gfx_setStringColor(-1);
            if (g_challenge.b08) {
                f = *(float *)&g_challenge.w04;
                n = (unsigned int)(100.0 * f);
                c = n % 100;
                n = f;
                gfx_drawStringf(16, 28, 15.5, 12, s_403740, n / 60, n % 60, c);
            } else if (g_challenge.b09) {
                gfx_drawStringf(17, 28, 15.5, 12, s_403750, g_challenge.w24, g_challenge.b09);
            }
        } else if ((g_9bdb10 & 3) == 1 || (g_9bdb10 & 3) == 2) {
            gfx_setStringColor(-1);
            gfx_drawStringf(16, 28, 15.5, 12, s_403760, g_9bd9f8 + 1);
        }
    }
}
