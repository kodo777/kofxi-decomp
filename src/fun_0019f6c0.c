#include "symbols.h"

/* pad_getScene06RequestStub 0x19F6C0, 16 bytes */
/* desc: Empty stub returning 0; hud_updateEntryAndCredits polls it each frame next to the coin/credit stubs and on a nonzero result calls
 * scene_requestId06 instead of the entry-prompt and credit updates. */
int pad_getScene06RequestStub(void)
{
    return 0;
}
