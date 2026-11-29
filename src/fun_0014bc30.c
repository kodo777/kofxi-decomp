#include "symbols.h"
extern void FUN_00886cc0(void);

extern unsigned char  g_35e078;
extern unsigned short g_35e1f0[];
extern int            g_392220[];
extern unsigned char  g_9cb269;
extern char s_3dceb0[];
extern char s_3dce38[];
extern void FUN_005072c0(void);
extern void file_loadAfsSync(int, void (*)(void));
extern void FUN_001284a8(char *, ...);

/* snd_loadBank 0x14BC30, 224 bytes */
/* desc: loads a sound bank if not current and prints "SOUND : [%02X] %s AcxReadStart" */
void snd_loadBank(unsigned char a)
{
    int i = a;
    if (g_35e078 != i) {
        file_loadAfsSync(g_35e1f0[i], FUN_00886cc0);
        g_35e078 = a;
        FUN_001284a8(s_3dceb0, i, g_392220[i]);
        FUN_001284a8(s_3dce38);
        if (i == 0) {
            if (g_9cb269 != 0) {
                file_loadAfsSync(1, FUN_005072c0);
            } else {
                file_loadAfsSync(2, FUN_005072c0);
            }
        }
    }
}
