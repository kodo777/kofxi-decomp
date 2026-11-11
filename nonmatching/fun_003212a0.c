/* NON-MATCHING best attempt: best 100.0% objdiff but make verify DIFFERENT: jump table is 24 bytes at 0x403EB0 and the 8 bytes 0x403EC8-0x403ECF (head of string g_403ec8, used by FUN_00321490) are inside the 16-aligned rodata range; C defining g_403ec8 (char[8]/int[2], after the function) lands at 0x403ED0 (16-aligned), so the symbol and bytes are off. Tried range 0x403ec0 (overflows into string), 0x403ed0 + const array. Code itself matches (unsigned short id = p[1] after the 0xFF fixup). */
#include "symbols.h"

extern int FUN_0018e810(int);
extern int FUN_0012ec30(void);
extern int FUN_00163100(int, int);
extern int FUN_0014b540(int, int, int);
extern int FUN_0014b730(int, int, int);

/* FUN_003212a0 0x3212A0, 368 bytes */
int FUN_003212a0(unsigned char *p, int a1)
{
    unsigned short id;
    if (p[1] == 255) p[1] = 0;
    id = p[1];
    switch (g_1dc03d8) {
    case 0:
        if (FUN_0018e810(id)) g_1dc03d8++;
        break;
    case 1:
        if (g_3663c0 == -1) {
            if (FUN_0012ec30()) g_1dc03d8++;
        }
        break;
    case 2:
        if (FUN_00163100(id, 0)) g_1dc03d8++;
        break;
    case 3:
        if (FUN_00163100(id, 1)) g_1dc03d8++;
        break;
    case 4:
        if (FUN_0014b540(id, a1 & 0xff, p[16])) g_1dc03d8 = 5;
        break;
    case 5:
        if (FUN_0014b730(id, a1 & 0xff, p[16])) {
            g_1dc03d8 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* head of the string at 0x403EC8, inside the 16-aligned rodata range; after the function so the jump table comes first */
const int g_403ec8[2] = { 0x5C4C4150, 0x2E434645 };
