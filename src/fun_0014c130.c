#include "symbols.h"
void FUN_001ba088(int a, int b);
void FUN_001bbb70(int a);

extern int g_8fe4c0;
extern unsigned char g_35e058;
extern int g_35e0b0[];
extern int g_35e080[];
extern int g_415d90;
extern unsigned char g_415d98;
extern unsigned char g_415d88;

/* snd_applySoundOptions 0x14C130, 432 bytes */
/* desc: Applies changes in the sound options (output mode and BGM volume level) to the sound system. */
void snd_applySoundOptions(void)
{
    int t;

    if (g_9cb268 != g_415d98) {
        if (g_9cb268 == 0) {
            FUN_001bbb70(0);
        } else {
            FUN_001bbb70(1);
        }
        g_415d98 = g_9cb268;
    }
    if (g_9cb269 != 0) {
        if (g_35e058 < 0x25) {
            t = g_9cb26a & 7;
            g_415d90 = g_35e080[t];
        } else {
            t = g_9cb26a & 7;
            g_415d90 = g_35e0b0[t];
        }
    } else {
        t = g_9cb26a & 7;
        g_415d90 = g_35e0b0[t];
    }
    if (g_415d88 != t) {
        g_415d88 = t;
        if (g_9cb269 != 0) {
            if (g_35e058 < 0x25) {
                g_415d90 = g_35e080[g_415d88];
            } else {
                g_415d90 = g_35e0b0[g_415d88];
            }
        } else {
            g_415d90 = g_35e0b0[g_415d88];
        }
        FUN_001ba088(g_8fe4c0, g_415d90);
    }
}
