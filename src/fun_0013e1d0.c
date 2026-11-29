#include "symbols.h"

extern unsigned char tbl_3dc870[];

/* com_getThreatRangeLimit 0x13E1D0, 48 bytes */
/* desc: Looks up the range-band limit for the attacker's current move id, defaulting to 3. */
int com_getThreatRangeLimit(int a0, char *a1)
{
    int v = tbl_3dc870[*(unsigned char *)(a1 + 516)];
    if (v == 0) {
        v = 3;
    }
    return v;
}
