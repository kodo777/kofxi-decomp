#include "symbols.h"

extern int fptodp(float f);                /* 0x1224C0 */
extern void FUN_0019f4e0(int a);           /* 0x19F4E0 */
extern void FUN_0019f4f0(void);            /* 0x19F4F0 */
extern void FUN_0019f500(void);            /* 0x19F500 */
extern void FUN_001a0560(void);            /* 0x1A0560 */
extern void FUN_00173c20(int *p);          /* 0x173C20 */
extern void FUN_0012fff0(void);            /* 0x12FFF0 */

/* FUN_001739c0 0x1739C0, 256 bytes */
void FUN_001739c0(void)
{
    unsigned int i = 0;
    int *obj;
    int *p;
    if (g_9b6dc0 != 0) {
      p = g_9b6bc0;
      do {
        obj = (int *)*p;
        if (obj[0xdc / 4] == 0) {
            FUN_001a0560();
        }
        if (g_9bd9c8 & 1) {
            FUN_0019f4e0(fptodp(*(float *)&g_9bd9c0));
            FUN_0019f500();
        }
        FUN_00173c20(obj);
        if (g_9bd9c8 & 2) {
            FUN_0019f4f0();
        }
        i++;
        p++;
      } while (i < (unsigned int)g_9b6dc0);
    }
    g_9b9df8 = g_9b9e00;
    g_9b6dc8 = 0;
    g_9b6dc0 = 0;
    FUN_0012fff0();
}
