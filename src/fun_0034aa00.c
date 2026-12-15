#include "symbols.h"

extern unsigned int g_1dfbe80;
extern void net_requestRecentList(void);
extern void net_recentListSelectLoop(void);
extern int net_isRecentEntryUnique(long);
extern unsigned char net_getNameListFlags(void *a);
extern void FUN_0020d6c0(void *dst, void *src);
extern void FUN_002099d0(void (*fn)(void));

typedef struct Grp {
    int pad0;
    int count;
    char pad8[0xdc];
    int n;
    char padE8[0x330 - 0xe8];
} Grp;
extern Grp g_1dedddc0;

#define E() (g_1dfbe80 * 0x22 + *(char **)&g_3d4098)

/* FUN_0034aa00 0x34AA00, 432 bytes */
#pragma optimization_level 3
void FUN_0034aa00(void)
{
    Grp *root = &g_1dedddc0;
    int i, j;
    for (i = 0; i < root->count; i++) {
        for (j = 0; j < root[i].n; j++) {
            FUN_0020d6c0(E() + 2, (char *)&root[i] + j * 0x94 + 0x110);
            if (net_isRecentEntryUnique(g_1dfbe80) != 0) {
                if (*(unsigned short *)(E() + 2) != 0xffff) {
                    *E() = 1;
                    *(E() + 1) = net_getNameListFlags(E() + 2);
                    g_1dfbe80++;
                }
            }
        }
    }
    if (g_1dfbe90 < 4) {
        g_1dfbe90++;
        FUN_002099d0(net_requestRecentList);
        return;
    }
    FUN_002099d0(net_recentListSelectLoop);
}
#pragma optimization_level reset
