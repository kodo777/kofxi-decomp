#include "symbols.h"

extern void stage_updateNodeTransforms(int *a, int b);

/* stage_updateTreeTransforms 0x30B230, 48 bytes */
/* desc: Per-frame wrapper that updates flagged node transforms from the tree root if there is one. */
void stage_updateTreeTransforms(int *a)
{
    if (*a != 0) {
        stage_updateNodeTransforms(a, *a);
    }
}
