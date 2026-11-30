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
extern struct F1A3E g_366de0[920];   /* 0x366DE0, file table: name, ?, f8, sector f18 */

/* file_loadDataFile 0x1A3F30, 416 bytes */
/* desc: looks up a DATA file in the disc table, reads its sectors and decompresses it into the destination buffer */
int file_loadDataFile(char *path, int base, int off)
{
    char buf[256];
    char arg[4];
    int new_var4;
    unsigned short new_var2;
    int new_var;
    char *p;
    unsigned int new_var5;
    int i;
    char *new_var3;
    struct F1A3E *ent;
    int adr;

    FUN_001297c8(buf, s_3e6860, path);
    for (p = buf; !*p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8(new_var3 = s_3e6870, buf);
    arg[0] = 30;
    arg[1] = 1;
    i = 0;
    arg[2] = 0;
    ent = g_366de0;
    for (;;) {
        if (FUN_00129e28(buf, ent->f0) == 0) break;
        new_var = 0;
        i++;
        ent++;
        if (i >= (new_var2 = 920)) {
            FUN_001284a8(s_3e6880, buf);
            *(int *)1 = 1;
            return new_var;
        }
    }
    FUN_001284a8(s_3e68a0);
    adr = base + off - (g_366de0[i].f18 << 11);
    new_var5 = i;
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[new_var5].f8 & 0xFFFFFFFF, g_366de0[new_var5].f18, adr, arg) == 0) {}
        FUN_0011b970(new_var4 = 0);
    } while (FUN_0011c658() != 0);
    return file_decompressLz(adr, base);
}
