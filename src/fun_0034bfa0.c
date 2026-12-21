#include "symbols.h"

typedef struct G {
    char pad0[0x20];
    char name2[0x20];
    unsigned int f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c;
    char pad70[0x20];
    char pad90[0x1f0 + 0x20 - 0x90];
} G;

extern G *g_3d4078;
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_0020d6c0(void *a, void *b);

/* FUN_0034bfa0 0x34BFA0, 672 bytes */
void FUN_0034bfa0(int n, unsigned int a, int *s)
{
    char *sp;

    switch (n) {
    case 0:
        FUN_00127120((char *)g_3d4078 + 0, (char *)s + 4, 0x20);
        FUN_00127120((char *)g_3d4078 + 0x20, (char *)s + 0x24, 0x20);
        g_3d4078->f58 = *s;
        g_3d4078->f5c = a;
        sp = (char *)s + 0x44;
        g_3d4078->f40 = str_nextInt(&sp);
        g_3d4078->f44 = str_nextInt(&sp);
        g_3d4078->f48 += str_nextInt(&sp);
        g_3d4078->f4c += str_nextInt(&sp);
        g_3d4078->f50 += str_nextInt(&sp);
        g_3d4078->f54 += str_nextInt(&sp);
        if (g_3d4078->f40 > 99) {
            g_3d4078->f40 = 99;
        }
        FUN_0020d6c0((char *)g_3d4078 + 0x70, (char *)g_3d4078 + 0x20);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x90), g_3d4078->f40);
        FUN_0020d850((short *)((char *)g_3d4078 + 0xb0), g_3d4078->f44);
        FUN_0020d850((short *)((char *)g_3d4078 + 0xd0), g_3d4078->f48);
        FUN_0020d850((short *)((char *)g_3d4078 + 0xf0), g_3d4078->f4c);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x110), g_3d4078->f50);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x130), g_3d4078->f54);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x150), g_3d4078->f58);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x170), g_3d4078->f5c);
        break;
    case 1:
        g_3d4078->f60 = *s;
        g_3d4078->f64 = a;
        FUN_0020d850((short *)((char *)g_3d4078 + 0x1d0), g_3d4078->f60);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x1f0), g_3d4078->f64);
    case 2:
        g_3d4078->f68 = *s;
        g_3d4078->f6c = a;
        FUN_0020d850((short *)((char *)g_3d4078 + 0x190), g_3d4078->f68);
        FUN_0020d850((short *)((char *)g_3d4078 + 0x1b0), g_3d4078->f6c);
        break;
    }
}
