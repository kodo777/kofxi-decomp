#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
void net_loadMessageFile(int a);
extern void D_343FF0(void);
extern void net_netcnfPromptInit(int);

/* net_netcnfCardErrorInit 0x345690, 256 bytes */
/* desc: Checks the memory card state, picks the matching error message and waits for a button before restarting the prompt. */
void net_netcnfCardErrorInit(void)
{
    int b;
    int a;
    int c;
    int i = 0;
    unsigned short v = g_1dfbe90;

    do {
        FUN_0011ee38(0, 0, &b, 0, &a);
        FUN_0011ed18(0, 0, &c);
        switch (c) {
        case -1:
            v = 53;
            break;
        case 0:
        case -2:
            if (b == 2) {
                if (a == 0) {
                    i++;
                    if (i < 5)
                        continue;
                }
                break;
            }
        default:
            v = 37;
            break;
        }
        break;
    } while (1);
    net_loadMessageFile(v);
    task_setOrCreate(D_343FF0, 1);
    scene_setCurrentAndNext((int)net_netcnfConfirmWaitLoop, net_netcnfPromptInit);
}
