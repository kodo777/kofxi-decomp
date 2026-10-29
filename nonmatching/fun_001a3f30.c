/* NON-MATCHING best attempt: 97.3%: adr = base+off-(tbl<<11) operand order (target adds s2+s1 first), hoisted &f8/&f18 pointers in s3/s4 swapped, addiu %lo placement in search loop; also original loop is 'while *p==0' bug (use !*p) */
#include "symbols.h"

extern void FUN_001284a8();
int FUN_00129e28(char *a, int b);
void FUN_0011c188(int a);
int FUN_0011c3a8(int a, int b, int c, char *d);
void FUN_0011b970(int a);
int FUN_0011c658(void);
int FUN_001a43f0(int a, int b);
extern char s_3e6860[], s_3e6870[], s_3e6880[], s_3e68a0[];
extern char g_366de0[];
extern int g_366df8[];

struct F1A3E { int f0; int pad[1]; int f8; int pad2[3]; int f18; int pad3[1]; };

/* FUN_001a3f30 0x1A3F30, 416 bytes */
int FUN_001a3f30(char *path, int base, int off)
{
    char buf[256];
    char arg[4];
    char *p;
    int i;
    struct F1A3E *ent;
    int adr;

    FUN_001297c8(buf, s_3e6860, path);
    for (p = buf; !*p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8(s_3e6870, buf);
    arg[0] = 30;
    i = 0;
    arg[2] = 0;
    arg[1] = 1;
    ent = (struct F1A3E *)g_366de0;
    for (;;) {
        if (FUN_00129e28(buf, ent->f0) == 0) break;
        i++;
        ent++;
        if (i >= 920) {
            FUN_001284a8(s_3e6880, buf);
            *(int *)1 = 1;
            return 0;
        }
    }
    FUN_001284a8(s_3e68a0);
    adr = base + off - (g_366df8[i * 8] << 11);
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(((struct F1A3E *)g_366de0)[i].f8, ((struct F1A3E *)g_366de0)[i].f18, adr, arg) == 0) {}
        FUN_0011b970(0);
    } while (FUN_0011c658() != 0);
    return FUN_001a43f0(adr, base);
}
