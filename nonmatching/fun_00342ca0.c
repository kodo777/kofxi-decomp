/* NON-MATCHING best attempt: retry: 97.9%: same size now; only v0/v1 swapped in 0x20 branch (target: cur in v0, max-1 in v1). Key: explicit if (v == max-1) {..=max-1} else {..=v+1} gives bnel structure. Tried int v reuse, separate int m result temp; untried: compare order (max-1 == v), unsigned temps, register decls. */
#include "symbols.h"

/* FUN_00342ca0 0x342CA0, 96 bytes */
unsigned char FUN_00342ca0(unsigned char max, unsigned char cur, unsigned short buttons)
{
    int v;
    int m;
    if (buttons & 0x80) {
        v = cur;
        if (v == 0) {
            v = 0;
        } else {
            v = v - 1;
        }
        cur = v;
    } else if (buttons & 0x20) {
        v = cur;
        if (v == max - 1) {
            m = max - 1;
        } else {
            m = v + 1;
        }
        cur = m;
    }
    return cur;
}
