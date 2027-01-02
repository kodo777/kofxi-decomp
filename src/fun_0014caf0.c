#include "symbols.h"
extern unsigned char g_35e068;
extern unsigned char g_35e350[];
/* K&R-style, as its definition (0x14CB80) */
extern int g_8fe4c0;
extern unsigned char g_415ce8;
extern unsigned char g_9cb269;
extern unsigned short g_35e230[];
extern unsigned short g_35e232[];
extern unsigned short g_35e234[];
void snd_playBgm();
void FUN_001b4a30(int a, int b);
void FUN_001bb010(int a, int b);
void FUN_001bc0e0(int a, void (*f)(void));
void snd_setBgmTrackVolume(unsigned char a);
void FUN_005072c0(void);
void FUN_001bbe20(int a, int b, int c);
void snd_playBgmByListIndex(int a);
void snd_playBgmFromMemory(unsigned char a);

/* snd_playBgmByListIndex 0x14CAF0, 48 bytes */
/* desc: Plays the BGM found at an index of the track list, as chosen in the sound settings scene. */
void snd_playBgmByListIndex(int a)
{
    a &= 0x3F;
    g_35e068 = a;
    snd_playBgm(g_35e350[a] | 0x400);
}
/* snd_playBgmFromMemory 0x14CB20, 96 bytes */
/* desc: Like snd_playBgm but restarts the BGM player on an in-memory data block instead of an AFS track. */
void snd_playBgmFromMemory(unsigned char a)
{
    snd_setBgmTrackVolume(a);
    FUN_001bb010(g_8fe4c0, 1);
    FUN_001b4a30(g_8fe4c0, 0);
    FUN_001bc0e0(g_8fe4c0, FUN_005072c0);
    FUN_001bb010(g_8fe4c0, 0);
}
/* snd_playBgm 0x14CB80, 224 bytes */
/* desc: Starts the BGM track given by id from a track table when none is already flagged as active. */
void snd_playBgm(id)   /* K&R-style definition: its callers pass an int (0x14CAF0 passes a track id | 0x400) */
    unsigned char id;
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
