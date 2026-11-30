#include "symbols.h"

extern void FUN_001284a8();
int FUN_00129e28(char *a, int b);
void FUN_0011c188(int a);
int FUN_0011c3a8(int a, int b, int c, char *d);
void FUN_0011b970(int a);
int FUN_0011c658(void);
extern char s_3e6860[], s_3e6870[], s_3e6880[], s_3e68a0[];
struct F1A3D { int f0; int pad[1]; int f8; int pad2[3]; long long f18; };
extern struct F1A3D g_366de0[920];

/* file_loadDataSync 0x1A3DB0, 384 bytes */
/* desc: Looks up a file under DATA in the disc table, reads it synchronously into a buffer and returns its size. */
int file_loadDataSync(void *path, int base)
{
    char buf[256];
    char arg[4];
    char *p;
    int i;
    struct F1A3D *ent;

    snd_updateFrame();
    FUN_001297c8(buf, s_3e6860, path);
    for (p = buf; *p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8(s_3e6870, buf);
    arg[0] = 30;
    arg[1] = 1;
    arg[2] = 0;
    for (;;) {
        i = 0;
        ent = g_366de0;
        for (;;) {
            if (FUN_00129e28(buf, ent->f0) == 0) goto found;
            i++;
            ent++;
            if (i >= 920) break;
        }
        FUN_001284a8(s_3e6880, buf);
    }
found:
    FUN_001284a8(s_3e68a0);
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[i].f8 & 0xFFFFFFFF, (int)g_366de0[i].f18, base, arg) == 0) {}
        FUN_0011b970(0);
    } while (FUN_0011c658() != 0);
    return (int)(g_366de0[i].f18 << 11);
}
