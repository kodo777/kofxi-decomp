#include "symbols.h"

extern void pad_getCoinSettingsStub(void *);
extern void pad_getCoinStatusStub(void *);
extern void pad_getCreditsStub(int, void *);
extern int pad_readButtons(int, int, int);

/* pad_checkPauseRequest 0x1745F0, 352 bytes */
/* desc: Checks a slot's controller and lock state and returns nonzero when its pause (start) input should be acted on. */
int pad_checkPauseRequest(int slot)
{
    struct { unsigned char hdr[24]; unsigned char t[1][3]; } s60;
    unsigned char sp30[48];
#define sp60 s60.hdr
    unsigned int i;
    int v;

    pad_getCoinSettingsStub(sp60);
    pad_getCoinStatusStub(sp30);
    if (sp60[1] == 0) {
        i = slot & 0xff;
        pad_getCreditsStub(0, s60.t[i]);
    } else {
        i = slot & 0xff;
        pad_getCreditsStub(i, s60.t[i]);
    }
    if (!(g_9bdad8 & (1 << (unsigned char)slot)) && !(g_9bda58[i] & 3)
        && ((v = g_9bdab8[i]) == 0 || v == 2 || g_sceneId == 0x303)) {
        if (g_gameMode == 0xE) {
            return pad_readButtons(g_9e9480, 0, 8) != 0;
        }
        if (g_9e9478 != 0) {
            return 0;
        }
        if (pad_readButtons((unsigned char)slot, 0, 8) != 0) {
            return 5;
        }
    }
    return 0;
}
