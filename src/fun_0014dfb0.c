#include "symbols.h"

extern int g_92ea30[];
extern signed char g_92ec3a;
extern unsigned char *snd_getGroup0SeTable(void);
extern unsigned char *snd_getGroup1SeTable(void);
extern unsigned char *snd_getGroup4SeTable(void);
extern void snd_startSeStub(int, int, int, int);
extern void snd_setSeParamStub(int, int);
extern void snd_setVolumeStub(int, int, int);

/* snd_startSeOnChannel 0x14DFB0, 304 bytes */
/* desc: Looks up a sound code in its group's effect table and starts it on the given channel, optionally at full volume. */
void snd_startSeOnChannel(unsigned int a, unsigned int b, int c)
{
    unsigned char *p;
    int *q;
    switch ((a >> 8) & 0xf) {
    case 0: p = snd_getGroup0SeTable(); break;
    case 1: p = snd_getGroup1SeTable(); break;
    case 4: p = snd_getGroup4SeTable(); break;
    default: return;
    }
    if (p) {
        p += (a & 0xff) * 8;
        q = &g_92ea30[b & 0xff];
        snd_startSeStub(*q, 0, (p[1] << 8) + p[0] & 0xffff, 0);
        snd_setSeParamStub(*q, ((unsigned int)p[4] >> 1) - 127);
        if (c) {
            snd_setVolumeStub(*q, 127, 0);
        } else {
            snd_setVolumeStub(*q, g_92ec3a, 0);
        }
    }
}
