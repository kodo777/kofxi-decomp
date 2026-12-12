#include "symbols.h"

extern int g_1dfbe80;
extern int g_1dfbe88;
extern unsigned short g_1dfbe96;
extern char *g_3d4060;
extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*)(void));
extern void net_setPendingScene(void (*)(void), void (*)(void));
extern void net_listNameConfirmInit(void);
extern void net_nameEntryInit(void);
extern void D_343FF0(void);
extern void net_listSelectRestoreCursor(void);

/* desc: Yes/no confirmation of an entered name that registers it unless it is a duplicate, or reopens name entry. */
void net_listNameConfirmLoop(void)
{
    int s1;
    int s0 = pad_readButtons(3, 0, 0) & 0xFFFF;
    if (s0 & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s0 & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 == 0) {
            switch (g_1dfbe88) {
            case 1:
                s1 = net_findNameListIndex(0, g_3d4060 + 0x220);
                break;
            case 2:
                s1 = net_findNameListIndex(1, g_3d4060 + 0x220);
                break;
            }
            if (s1 == -1) {
                FUN_002099d0(net_listRegisterName);
                net_listRegisterName();
            } else {
                net_loadMessageFile(0x45);
                task_setOrCreate(D_343FF0, 1);
                FUN_002099d0(net_listDuplicateConfirmLoop);
            }
        } else {
            net_setPendingScene(net_listNameConfirmInit, net_listSelectRestoreCursor);
            g_1dfbe80 = g_1dfbe96;
            FUN_002099d0(net_nameEntryInit);
        }
    }
}
