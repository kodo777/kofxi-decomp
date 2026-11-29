#include "symbols.h"

/* pause_requestCommandListRender 0x3122A0, 16 bytes */
/* desc: Flags the command list to be redrawn. */
void pause_requestCommandListRender(void)
{
    g_1d4d930 = 1;
}
