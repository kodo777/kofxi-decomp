/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): exact match in the pilot compare (build/audit/pilot.py; not yet fn.py check). */
#include "symbols.h"
extern int side_getPointActor(int);
int FUN_0015ab90(int a0, int *a1, short *a2) {
    char *p = (char *)a1[4];
    if (p == 0) return 0;
    side_getPointActor(*(int *)(p + 0xdc));
    *(short *)(p + 0x4f8) = *a2 + 1;
    *(short *)(p + 0x4f6) = 8;
    return 0;
}
