#include "symbols.h"
extern int FUN_0014b730(int, int, int);

extern int FUN_0018e810(int);
extern int FUN_0012ec30(void);
extern int FUN_00163100(int, int);
extern int FUN_0014b540(int, int, int);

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

