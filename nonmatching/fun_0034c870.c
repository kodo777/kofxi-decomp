/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): exact match in the pilot compare (not yet fn.py check). */
#include "symbols.h"
extern short D_01DFBE92, D_01DFBE9A;
extern void clearBuf_1de4380(void);
extern void net_startScreenEnter(void (*)(void));
extern void FUN_0034c5d0(void), FUN_0034c8c0(void);
void FUN_0034c870(void) {
    D_01DFBE92 = 0;
    task_setOrCreate(FUN_0034c5d0, 1);
    clearBuf_1de4380();
    D_01DFBE9A = 0;
    net_startScreenEnter(FUN_0034c8c0);
}
