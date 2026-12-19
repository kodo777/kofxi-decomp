/* libpad on the host. M0: port 0 holds a DualShock 2 in analog mode, port 1 is empty; no buttons are pressed. M1 feeds SDL3
   input into the same calls (docs/PORT-DESIGN.md section 1: same button-word layout). States as libpad defines them:
   0 disconnected, 1 finding the pad, 2 stable (scePadStateFindCTP1), 5 exec-cmd, 6 stable, 7 error. */
#include "ps2rt.h"

static int connected(int port) { return port == 0; }

int FUN_0011cad0(int mode) { (void)mode; return 1; }                                   /* scePadInit */
int FUN_0011cf28(int port, int slot, void *dmabuf) { (void)port; (void)slot; (void)dmabuf; return 1; }   /* scePadPortOpen */
int FUN_0011d3f0(int port, int slot) { (void)slot; return connected(port) ? 6 : 0; }  /* scePadGetState */
/* scePadInfoMode(port, slot, term, offs): term 4 (InfoModeIdTable) with offs -1 = the number of modes (digital, analog) */
int FUN_0011d818(int port, int slot, int term, int offs)
{
    (void)slot;
    if (!connected(port)) return 0;
    if (term == 4 && offs == -1) return 2;
    if (term == 4) return offs == 0 ? 4 : 7;   /* mode ids: 4 digital, 7 analog (DualShock) */
    if (term == 1) return 7;                   /* InfoModeCurID: analog */
    return 0;
}
int FUN_0011d950(int port, int slot, int mode, int lock) { (void)port; (void)slot; (void)mode; (void)lock; return 1; }   /* scePadSetMainMode */

/* scePadRead(port, slot, data) (0x11D378): 0 for a port that was never opened; otherwise copies the IOP's last controller frame
   (0x11D1C8 reads the 128-byte DMA frame) into data, as many bytes as the frame's length word says, and returns that length.
   M0 values from the PCSX2 main-menu snapshot (build/mipsdiff/base.bin, 2026-12-19): port 0 (analog DualShock 2, nothing held)
   gives 32 bytes 00 73 FF FF 7F 7F 7F 7F, zeros, and 0x5A in the last byte (the pad protocol's response byte); sticks rest at
   0x7F. Port 1 (empty) returns 0 and leaves data alone. */
int FUN_0011d378(int port, int slot, unsigned char *data)
{
    static const unsigned char frame[32] = { 0x00, 0x73, 0xFF, 0xFF, 0x7F, 0x7F, 0x7F, 0x7F, [31] = 0x5A };
    int i;
    (void)slot;
    if (!connected(port)) return 0;
    for (i = 0; i < 32; i++) data[i] = frame[i];
    return 32;
}
