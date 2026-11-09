/* NON-MATCHING best attempt: best 97.6%: case1 store of 0xE0 to D_009BDB8C+i*0x248 gets scheduled into beqz delay slot (ours 300 bytes vs 304, target keeps store before load + nop); tried volatile on store/load, pointer temps, single base D_009BDB5C+0x30 (merges, 94%); case0 needs ee4|=0x40 before ee8=7 */
#include "symbols.h"

extern unsigned char g_1dfbed2;
extern int g_1dfbee0;
extern int g_1dfbee4;
extern int g_1dfbee8;
extern int g_1dfbef4;
extern short g_1dfbf0a;
extern short g_9bda62;
extern short g_9bda64;
extern char D_009BDB5C[];
extern char D_009BDB8C[];
extern int FUN_0018a040(int);

/* FUN_00355ed0 0x355ED0, 304 bytes */
int FUN_00355ed0(void)
{
    int i;
    int r;
    int *p;
    unsigned int *q;
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee4 |= 0x40;
        g_1dfbee8 = 7;
        g_1dfbf0a = -1;
        g_9bda64 = -1;
        g_9bda62 = -1;
        g_1dfbef4 = 0;
        g_1dfbed2 += 1;
        break;
    case 1:
        i = g_9e9720 ^ 1;
        p = (int *)(D_009BDB8C + i * 0x248);
        q = (unsigned int *)(D_009BDB5C + i * 0x248);
        *p = 0xE0;
        if (*q & 0x100) {
            g_1dfbee0 |= 0x20;
            return 0;
        }
        r = FUN_0018a040(i);
        if ((g_1dfbee0 & 0x20) && (*(unsigned int *)(r + 0x494) & 1)) {
            return 1;
        }
        break;
    }
    return 0;
}
