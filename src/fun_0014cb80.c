#include "symbols.h"
void FUN_001b4a30(int a, int b);
void FUN_001bb010(int a, int b);
void FUN_001bbe20(int a, int b, int c);

extern int g_8fe4c0;
extern unsigned char g_415ce8;
extern unsigned char g_9cb269;
extern unsigned short g_35e230[];
extern unsigned short g_35e232[];
extern unsigned short g_35e234[];
void snd_setBgmTrackVolume(unsigned char id);

/* FUN_0014cb80 0x14CB80, 224 bytes */
void FUN_0014cb80(unsigned char id)
{
    unsigned short v;
    unsigned int i;

    if (g_415ce8 == 0) {
        i = (unsigned short)((id & 0xff) * 3);
        g_415ce8 = g_35e234[i];
        if (g_9cb269 != 0) {
            v = g_35e230[i];
        } else {
            v = g_35e232[i];
        }
        snd_setBgmTrackVolume(id);
        FUN_001bb010(g_8fe4c0, 1);
        FUN_001b4a30(g_8fe4c0, 0);
        FUN_001bbe20(g_8fe4c0, 0, v);
        FUN_001bb010(g_8fe4c0, 0);
    }
}
