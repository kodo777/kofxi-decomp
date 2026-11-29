#include "symbols.h"

/* bullet_cmdRequestStepAdvance 0x145B90, 32 bytes */
/* desc: Script command that sets bit 4 of the script flags at +0x438, which makes the step end advance to the following commands. */
int bullet_cmdRequestStepAdvance(void *a, unsigned char *b)
{
    b[0x438] |= 4;
    return 0;
}
