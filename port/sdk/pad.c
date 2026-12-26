/* libpad on the host: port 0 holds a DualShock 2 in analog mode, port 1 is empty. Buttons come from --pad scripts and, with
   --window, the keyboard and an SDL3 gamepad (port/platform/window.c), in libpad's button-word layout (docs/PORT-DESIGN.md
   section 1). States as libpad defines them:
   0 disconnected, 1 finding the pad, 2 stable (scePadStateFindCTP1), 5 exec-cmd, 6 stable, 7 error. */
#include "ps2rt.h"
#include <stdlib.h>
#include <string.h>

/* scripted input (--pad FRAME[+N]:BUTTON[,BUTTON...], repeatable): the buttons are held on port 0 from sceGsSyncV call FRAME for
   N frames (default 4). The button word is libpad's, active low: data[2] SELECT L3 R3 START UP RIGHT DOWN LEFT (bits 0-7),
   data[3] L2 R2 L1 R1 TRIANGLE CIRCLE CROSS SQUARE. */
static struct { unsigned from, to; unsigned short mask; } script[256];
static int nscript;
static const char *const names[16] = { "SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT",
                                       "L2", "R2", "L1", "R1", "TRIANGLE", "CIRCLE", "CROSS", "SQUARE" };
int port_pad_script(const char *spec)
{
    char *end, buf[256];
    unsigned from = (unsigned)strtoul(spec, &end, 10), n = 4;
    if (*end == '+') n = (unsigned)strtoul(end + 1, &end, 10);
    if (*end != ':' || nscript >= 256) return -1;
    unsigned short mask = 0;
    strncpy(buf, end + 1, sizeof buf - 1); buf[sizeof buf - 1] = 0;
    for (char *t = strtok(buf, ","); t; t = strtok(NULL, ",")) {
        int k;
        for (k = 0; k < 16 && strcmp(t, names[k]); k++) ;
        if (k == 16) return -1;
        mask |= (unsigned short)(1u << k);
    }
    script[nscript].from = from; script[nscript].to = from + n; script[nscript].mask = mask; nscript++;
    return 0;
}
static unsigned short held(void)
{
    unsigned short m = 0;
    for (int i = 0; i < nscript; i++) if (port_frames >= script[i].from && port_frames < script[i].to) m |= script[i].mask;
    return m;
}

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
/* scePadSetActAlign(port, slot, data[6]) (0x11DA08): copies the six actuator alignment bytes into the library's port work area
   and sends them to the IOP; 1 when the pad's state frame is stable (byte 114 == 1) and the request went out, else 0. Port 0's
   DualShock 2 always accepts it; nothing in the game reads the work area copy. */
int FUN_0011da08(int port, int slot, char *data) { (void)slot; (void)data; return connected(port) ? 1 : 0; }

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
    unsigned short m = held() | port_input_buttons();
    for (i = 0; i < 32; i++) data[i] = frame[i];
    port_input_sticks(data + 4);
    data[2] = (unsigned char)~(m & 0xFF); data[3] = (unsigned char)~(m >> 8);
    return 32;
}
