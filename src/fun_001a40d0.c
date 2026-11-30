#include "symbols.h"

extern void FUN_001284a8();
int FUN_00129e28(char *a, int b);
void FUN_0011c188(int a);
int FUN_0011c3a8(int a, int b, int c, char *d);
void FUN_0011b970(int a);
int FUN_0011c658(void);
int file_decompressLz(int a, int b);
extern char s_3e6860[], s_3e6870[], s_3e6880[], s_3e68a0[];
struct F1A3E { int f0; int pad[1]; int f8; int pad2[3]; int f18; int pad3[1]; };
extern struct F1A3E g_366de0[920];

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

/* file_loadCompressedDataSync 0x1A40D0, 416 bytes */
/* desc: Reads a compressed DATA file to the end of a buffer, decompresses it to the start and returns the output size. */
int file_loadCompressedDataSync(char *path, int base, int off)
{
    char buf[256];
    char arg[4];
    char *p;
    int i;
    struct F1A3E *ent;
    int adr;
    unsigned int new_var5;

    FUN_001297c8(buf, s_3e6860, path);
    for (p = buf; !*p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8(s_3e6870, buf);
    arg[0] = 30;
    arg[1] = 1;
    i = 0;
    arg[2] = 0;
    ent = g_366de0;
    for (;;) {
        if (FUN_00129e28(buf, ent->f0) == 0) break;
        i++;
        ent++;
        if (i >= 920) {
            FUN_001284a8(s_3e6880, buf);
            ((Unal *)0)->v = 1;
            return 0;
        }
    }
    FUN_001284a8(s_3e68a0);
    adr = base + off - (g_366de0[i].f18 << 11);
    new_var5 = i;
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[new_var5].f8 & 0xFFFFFFFF, g_366de0[new_var5].f18, adr, arg) == 0) {}
        FUN_0011b970(0);
    } while (FUN_0011c658() != 0);
    return file_decompressLz(adr + 4, base);
}
