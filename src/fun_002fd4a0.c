#include "symbols.h"

extern void FUN_00127120(void *dst, void *src, int n);
extern unsigned char *g_1cb0c50;
extern unsigned char g_9cb288;
extern unsigned char g_9cb290[];
extern unsigned char g_9cb250[];
extern unsigned char g_9bec40[];
extern unsigned char D_9BF240[];

#pragma pack(1)
typedef struct {
    char pad;
    int v;
} Unal;
#pragma pack()

/* save_buildFile 0x2FD4A0, 704 bytes */
int save_buildFile(void)
{
    short ver = 0x80;
    unsigned char *p;

    FUN_001272d8(g_1cb0c50, 0, 0x295B8);
    p = g_1cb0c50;
    FUN_00127120(p + 4, &ver, 2);
    FUN_00127120(p + 6, D_9BF240, 0xC000);
    FUN_00127120(p + 0xC006, g_9bef90, 0x2A8);
    FUN_00127120(p + 0xC2AE, g_9bece0, 0x2A8);
    p[0xC556] = g_9cb288;
    FUN_00127120(p + 0xC557, g_9cb290, 0x1CC24);
    FUN_00127120(p + 0x2917B, (void *)&g_9cb280, 7);
    FUN_00127120(p + 0x29182, &g_gameOpts, 11);
    FUN_00127120(p + 0x2918D, &g_9cb268, 4);
    FUN_00127120(p + 0x29191, g_9cb250, 18);
    FUN_00127120(p + 0x291A3, &g_practice, 11);
    FUN_00127120(p + 0x291AE, g_9bec50, 0x2A);
    FUN_00127120(p + 0x291D8, g_9bec90, 0x4A);
    FUN_00127120(p + 0x29222, &g_9bec80, 2);
    FUN_00127120(p + 0x29224, g_92edf0, 0xA0);
    FUN_00127120(p + 0x292C4, g_92ed50, 0xA0);
    FUN_00127120(p + 0x29364, g_92ee90, 0xA0);
    FUN_00127120(p + 0x29404, g_92ec50, 0x78);
    FUN_00127120(p + 0x2947C, g_92ecd0, 0x78);
    FUN_00127120(p + 0x294F4, &g_1dfbea8, 4);
    FUN_00127120(p + 0x294F8, g_9bec40, 6);
    save_computeChecksums(g_1cb0c50);
    if ((int)(p + 0x294FE) >= (int)g_1cb0c50 + 0x295B8)
        ((Unal *)0)->v = 1;
    return 1;
}
