#include "symbols.h"

/* bullet_applyFlagBranches 0x14A6E0, 528 bytes */
/* desc: Calls the script branch helper FUN_00141c70 for each of a series of set condition flags on the object. */
void bullet_applyFlagBranches(Actor *p)
{
    if (p->i410 & 0x200000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x400000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x800000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x1000000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x20000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x40000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x80000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x100000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i410 & 0x2000000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x100) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x200) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x400) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x800) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x1000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x2000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x4000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->h46c & 0x8000) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i474 & 1) FUN_00141c70((Actor *)(((char *)p)));
    if (p->i474 & 2) FUN_00141c70((Actor *)(((char *)p)));
}
