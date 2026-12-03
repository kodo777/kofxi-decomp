#include "symbols.h"

typedef struct S14e250 { char pad[0x20]; char f20; } S14e250;
typedef struct E14e250 { int a; char b; } E14e250;

extern int g_92ea30[];
extern E14e250 g_92eac0[];
extern char g_92eac4[];
extern char s_3dcfc0[];
extern void snd_setVolumeStub(int, int, int);
extern void task_destroy(int);

/* snd_controlFade 0x14E250, 240 bytes */
/* desc: either stops one sound and its task, or creates a "SOUND_FADE" task */
void snd_controlFade(unsigned char a, unsigned char b)
{
    int o;
    switch (a) {
    case 0:
        o = b;
        if (o < 32) {
            snd_setVolumeStub(g_92ea30[o], 0, 500);
            o = o * 8;
            if (*(int *)((char *)g_92eac0 + o)) {
                task_destroy(*(int *)((char *)g_92eac0 + o));
                *(int *)((char *)g_92eac0 + o) = 0;
                g_92eac4[o] = 0;
            }
        }
        break;
    case 1:
        if (b < 6) {
            char *p = task_create(snd_SoundFadeTask, s_3dcfc0, 0x39, 0x24, 0)->work;
            p[0x20] = 0;
            p[8] = b;
        }
        break;
    }
}
