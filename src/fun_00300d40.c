#include "symbols.h"
extern void FUN_002fda70(void);

extern char s_4031a0[];

/* net_kddiCheckFile 0x300D40, 160 bytes */
/* desc: Checks that the KDDI file exists on the memory card and continues to reading it. */
void net_kddiCheckFile(void)
{
    int v;

    FUN_0011f028(0, 0, s_4031a0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v < -10) {
        net_kddiShowMessageConfirm(17, FUN_002fda70);
        return;
    }
    if (v <= 0) {
        net_kddiShowMessageConfirm(24, FUN_002fda70);
        return;
    }
    net_kddiShowMessageBrief(38, net_kddiLoadFile);
}
