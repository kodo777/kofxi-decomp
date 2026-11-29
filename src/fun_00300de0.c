#include "symbols.h"
extern void FUN_002fda70(void);

extern void FUN_0011ee38(int a, int b, int c, int d, int e);
extern void FUN_0011ed18(int a, int b, int *out);
extern void net_kddiShowMessageTimed(int a, int b);

/* fun_00300de0 0x300DE0, 112 bytes */
/* desc: Reads the KDDI file and shows the success or failure message. */
void net_kddiLoadFile(void)
{
    int v;

    FUN_0011ee38(0, 0, 0, 0, 0);
    FUN_0011ed18(0, 0, &v);
    if (net_kddiReadFile() != 0) {
        net_kddiShowMessageTimed(14, 1);
        return;
    }
    net_kddiShowMessageConfirm(17, FUN_002fda70);
}
