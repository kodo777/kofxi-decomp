#include "symbols.h"

/* net_getMatchRule 0x342E60, 48 bytes */
/* desc: Returns the network match rule (1 when the lobby type is 0, else g_1de4308), which scene_ModeSetup maps to play style and
 * options. */
int net_getMatchRule(void)
{
    if (g_1dedd90 == 0) {
        return 1;
    }
    return g_1de4308;
}
