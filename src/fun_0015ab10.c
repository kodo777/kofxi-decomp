#include "symbols.h"

extern char *side_getPointActor(int p);
extern void array_setS16(short *arr, int idx, int val);

/* fx_cmdSetPointActorColorEffect 0x15AB10, 128 bytes */
/* desc: Effect command that sets colour effect candidate 1 of the side's point actor to n + 2 and runs effect command 0x102 with
 * n. */
int fx_cmdSetPointActorColorEffect(int a0, char *a1, char *a2)
{
    int ret;
    char *p;
    int n;

    if (*(char **)(a1 + 16) == 0) {
        return 0;
    }
    p = side_getPointActor(*(int *)(*(char **)(a1 + 16) + 0xdc));
    n = *(short *)(a2 + 8);
    array_setS16((short *)(p + 0x28c), 1, n + 2);
    fx_runCommand(0x102, side_getMemberTask(*(unsigned int *)(p + 0xdc)), n);
    return ret;
}
