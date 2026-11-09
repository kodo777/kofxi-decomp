#include "symbols.h"

extern int fptodp(float f);  /* 0x1224C0 */
extern void FUN_0031f0a0(int d);
extern void FUN_0020c600(int a);
extern void FUN_0020c550(void);
extern void FUN_0020c180(int a);
extern void FUN_0020c2e0(int a);
extern void FUN_0020d030(int a);
extern void FUN_0020d430(void);
extern void FUN_0020cd00(void);
extern int g_9eb7e8;

/* FUN_0020ebb0 0x20EBB0, 336 bytes */
void FUN_0020ebb0(void)
{
    int t;
    float f;
    if (g_1c0a060 != 0) {
        if (g_1c0a070 != 0) {
            FUN_0020c600(0);
        }
        if (g_1c0a068 != 0) {
            FUN_0020c550();
        }
        if (g_1c0a060 & 1) {
            FUN_0020c180(g_9eb7e8);
        }
        if (g_1c0a060 & 2) {
            FUN_0020c2e0((int)g_9eb7d8);
        }
        t = g_1c0a060 & 0xC;
        if (t != 0) {
            FUN_0020d030(t >> 3);
        }
        if (g_1c0a060 & 0x10) {
            FUN_0020d430();
        }
        if (g_1c0a060 & 0x20) {
            FUN_0020cd00();
        }
        if (g_1c0a078 != 0) {
            FUN_0020c600(1);
        }
        f = *(float *)&g_9bd9c0;
        if (f) {
            FUN_0031f0a0(fptodp(f));
        }
        g_1c0a060 = 0;
        g_1c0a070 = 0;
        g_1c0a078 = 0;
        g_1c0a068 = 0;
    }
}
