/* NON-MATCHING best attempt: 97.3%: after retry: g_366de0 is now a struct array (0x20-byte entries, f18 was g_366df8; same 97.3%). Remaining: base+off sum lands in v1 instead of v0 (table load order), &f8/&f18 hoisted into s4/s3 swapped, addiu %lo(g_366de0) scheduled 2 slots early. Retry tried: struct table, adr split into two statements (96.9%), ent-> in retry loop (90.0%, extra frame), explicit hoisted field pointers (82.8%). */
#include "symbols.h"

extern void FUN_001284a8();
int FUN_00129e28(char *a, int b);
void FUN_0011c188(int a);
int FUN_0011c3a8(int a, int b, int c, char *d);
void FUN_0011b970(int a);
int FUN_0011c658(void);
int FUN_001a43f0(int a, int b);
extern char s_3e6860[], s_3e6870[], s_3e6880[], s_3e68a0[];
struct F1A3E { int f0; int pad[1]; int f8; int pad2[3]; int f18; int pad3[1]; };
extern struct F1A3E g_366de0[920];   /* 0x366DE0, file table: name, ?, f8, sector f18 */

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
    ent = g_366de0;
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
    adr = base + off - (g_366de0[i].f18 << 11);
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[i].f8, g_366de0[i].f18, adr, arg) == 0) {}
        FUN_0011b970(0);
    } while (FUN_0011c658() != 0);
    return FUN_001a43f0(adr, base);
}
