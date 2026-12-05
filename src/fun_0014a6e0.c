#include "symbols.h"

/* bullet_applyFlagBranches 0x14A6E0, 528 bytes */
/* desc: Calls the script branch helper bullet_requestStepAdvance for each of a series of set condition flags on the object. */
void bullet_applyFlagBranches(Actor *p)
{
    if (p->branchFlags & 0x200000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x400000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x800000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x1000000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x20000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x40000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x80000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x100000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->branchFlags & 0x2000000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x100) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x200) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x400) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x800) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x1000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x2000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x4000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->edgeBranchFlags & 0x8000) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->condAdvanceFlags & 1) bullet_requestStepAdvance((Actor *)(((char *)p)));
    if (p->condAdvanceFlags & 2) bullet_requestStepAdvance((Actor *)(((char *)p)));
}
