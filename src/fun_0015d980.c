#include "symbols.h"

extern char g_9b4070[];
extern char g_9b4078[];
extern int g_9b407c[];
extern char g_9b4080[];
extern char g_9b4074;

/* fx_clearSideScreenDim 0x15D980, 208 bytes */
/* desc: Zeroes the side's screen dim counter and records (g_9b4070 group, as used by fx_opBeginScreenDim/fx_opEndScreenDim) and
 * sends effect request 0x34 to the member task. */
void fx_clearSideScreenDim(Actor *p)
{
    g_9b4070[(p->id & 0xc) >> 2] = 0;
    g_9b4078[((p->id & 0xc) >> 2) * 0x24] = 0;
    *(int *)((char *)g_9b407c + ((p->id & 0xc) >> 2) * 0x24) = 0;
    g_9b4080[((p->id & 0xc) >> 2) * 0x24] = 0;
    fx_runCommand(0x34, side_getMemberTask(p->id), 0, 0);
    g_9b4074 = 0;
}
