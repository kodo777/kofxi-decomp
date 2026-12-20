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

/* sceDmaSend(chan, tag) (0x102810): starts `chan` in source-chain mode at the DMA tag `tag` (0x102480 turns a scratchpad
   address into its 0x80000000 form; 0x102388 waits for the channel first). Here the chain is walked at once and each transfer
   reported to the platform (GIF channel only; the game sends nothing else this way). Tag IDs: 0 refe, 1 cnt, 2 next, 3 ref,
   4 refs, 5 call, 6 ret, 7 end; ADDR is bits 32-62 (bit 63 = scratchpad); call/ret use the two-level address stack. */
#define DMA_GIF_CHAN 0x1000A000u
void FUN_00102810(unsigned int chan, unsigned int tag)
{
    unsigned int asp[2]; int nasp = 0, n;
    if (chan != DMA_GIF_CHAN) { port_log("sceDmaSend on channel 0x%08X: ignored", chan); return; }
    for (n = 0; n < 100000; n++) {
        unsigned long long t;
        unsigned int qwc, id, addr, data = tag + 16, next = 0;
        int done = 0;
        if ((tag >> 28) == 7 || (tag & 0x80000000u)) tag = 0x70000000u | (tag & 0x3FF0u);   /* scratchpad */
        t = *(unsigned long long *)(unsigned long)tag;
        qwc = (unsigned int)(t & 0xFFFF); id = (unsigned int)(t >> 28) & 7;
        addr = (unsigned int)(t >> 32) & 0x7FFFFFF0u;
        if ((t >> 63) & 1) addr = 0x70000000u | (addr & 0x3FF0u);
        switch (id) {
        case 0: data = addr; done = 1; break;                        /* refe */
        case 1: next = tag + 16 + 16 * qwc; break;                    /* cnt */
        case 2: next = addr; break;                                   /* next */
        case 3: case 4: data = addr; next = tag + 16; break;          /* ref, refs */
        case 5: if (nasp < 2) asp[nasp++] = tag + 16 + 16 * qwc; next = addr; break;   /* call */
        case 6: if (nasp) next = asp[--nasp]; else done = 1; break;   /* ret */
        case 7: done = 1; break;                                      /* end */
        }
        if (qwc) port_gif_send(data, qwc);
        if (done) return;
        tag = next;
    }
    port_log("sceDmaSend: a chain of more than 100000 tags (a loop?)");
}

/* sceDmaSync(chan, mode, timeout) (0x102AB0): mode 1 returns the channel's CHCR STR bit (busy), any other mode waits for the
   channel (0x102388) and returns 0. A host send completes inside sceDmaSend, so the channel is never busy. */
int FUN_00102ab0(unsigned int chan, int mode, int timeout) { (void)chan; (void)mode; (void)timeout; return 0; }
