/* libmc (memory card) on the host. M0 models empty slots ("no card"); M2 maps a card to a host file. */
#include "ps2rt.h"

int FUN_0011e200(void) { return 0; }   /* sceMcInit: the RPC binds; < 0 makes the game print and crash (0x2FD060) */

/* sceMcGetInfo(port, slot, &type, &free, &format) is asynchronous: the request is accepted (0) and the results land when
   sceMcSync reports it finished. "No card": type 0, free 0, format 0, result -10 (CONFIRM: the values PCSX2 gives with an
   empty slot; save_bootDetectCard then shows its no-card choice since type != 2). */
static int *mc_type, *mc_free, *mc_format, mc_pending;
int FUN_0011ee38(int port, int slot, int *type, int *free_, int *format)
{
    (void)port; (void)slot;
    mc_type = type; mc_free = free_; mc_format = format; mc_pending = 1;
    return 0;
}

/* sceMcSync(mode, &cmd, &result): 1 = the last request finished (cmd sceMcFuncNoCardInfo 1, result -10), -1 = none pending */
int FUN_0011ed18(int mode, int *cmd, int *result)
{
    (void)mode;
    if (!mc_pending) return -1;
    mc_pending = 0;
    if (mc_type) *mc_type = 0;
    if (mc_free) *mc_free = 0;
    if (mc_format) *mc_format = 0;
    if (cmd) *cmd = 1;
    if (result) *result = -10;
    return 1;
}
