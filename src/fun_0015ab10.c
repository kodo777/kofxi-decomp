#include "symbols.h"

extern char *side_getPointActor(int p);
extern void array_setS16(short *arr, int idx, int val);

/* FUN_0015ab10 0x15AB10, 128 bytes */
int FUN_0015ab10(int a0, char *a1, char *a2)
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
    FUN_0015c870(0x102, side_getMemberTask(*(unsigned int *)(p + 0xdc)), n);
    return ret;
}
