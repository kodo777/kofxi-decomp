#include "symbols.h"
extern void FUN_00886cc0(void);

extern unsigned char  g_35e078;
extern unsigned short g_35e1f0[];
extern int            g_392220[];
extern unsigned char  g_9cb269;
extern char s_3dceb0[];
extern char s_3dce38[];
extern void FUN_005072c0(void);
extern void FUN_0014adf0(int, void (*)(void));
extern void FUN_001284a8(char *, ...);

/* FUN_0014bc30 0x14BC30, 224 bytes */
void FUN_0014bc30(unsigned char a)
{
    int i = a;
    if (g_35e078 != i) {
        FUN_0014adf0(g_35e1f0[i], FUN_00886cc0);
        g_35e078 = a;
        FUN_001284a8(s_3dceb0, i, g_392220[i]);
        FUN_001284a8(s_3dce38);
        if (i == 0) {
            if (g_9cb269 != 0) {
                FUN_0014adf0(1, FUN_005072c0);
            } else {
                FUN_0014adf0(2, FUN_005072c0);
            }
        }
    }
}
