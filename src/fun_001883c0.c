#include "symbols.h"

extern int FUN_00168e60(void);

/* fun_001883c0 0x1883C0, 112 bytes */
/* desc: State check that runs the command handler chosen by the actor's current state bits through FUN_00168e60. */
short actor_checkStateCommands(char *a)
{
    unsigned short r;
    if (*(int *)(a + 1180) & 0x08000100) {
        return -1;
    }
    if (*(int *)(a + 1172) & 1) {
        return -1;
    }
    r = FUN_00168e60();
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
