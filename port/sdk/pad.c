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
