/* libdma / kernel / VIF pieces on the host. The GIF channel (DMA 2) is the only one the game uses (docs/PORT-DESIGN.md
   section 1); a transfer hands its packet to the platform (port_gif_send), which M1's GS interpreter consumes. */
#include "ps2rt.h"

void FUN_0010cee0(int mode) { (void)mode; }   /* FlushCache (syscall 100): nothing to flush on the host */
void FUN_00103068(void) {}                    /* VIF1 reset (writes VIF1 FBRST/ERR): no VIF on the host */
void FUN_001003d0(void) {}                    /* GIF/VU1 reset (VIF0/VU1 FBRST, GIF CTRL, PATH3 mask from 0x358420) */

/* sceDmaReset(enable) (0x102508): clears the channel registers and sets DMAE; returns the old DMAE bit, 1 once a reset has run */
int FUN_00102508(int enable) { static int dmae; int old = dmae; if (enable == 1) dmae = 1; return old; }

/* sceDmaGetChan(ch) (0x1024E0): the channel's register address from the table at 0x358460 (0 for ch >= 10); the game only
   passes it back to the DMA calls */
unsigned int FUN_001024e0(unsigned int ch) { return ch < 10 ? ((unsigned int *)0x358460)[ch] : 0; }

/* sceGsPutDrawEnv(giftag) (0x100CD8): a normal-mode GIF DMA of NLOOP + 1 qwords starting at the GIF tag; returns 0 */
int FUN_00100cd8(unsigned long long *tag)
{
    port_gif_send((unsigned int)tag, (unsigned int)((int)(*tag & 0x7FFF) + 1));
    return 0;
}
