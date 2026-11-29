#include "symbols.h"

extern void stage_findNodeInTree(int a);

/* stage_findNode 0x3087C0, 16 bytes */
/* desc: Searches the node tree from the root held at the given pointer. */
void stage_findNode(int *p)
{
    stage_findNodeInTree(*p);
}
