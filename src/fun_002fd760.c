#include "symbols.h"

extern void FUN_00127120(void *dst, void *src, int n);
extern void FUN_002099d0(void (*fn)(void));
extern unsigned char *g_1cb0c50;
extern unsigned char g_9cb288;
extern unsigned char g_9cb290[];
extern unsigned char g_9cb250[];
extern unsigned char g_9bec40[];
extern unsigned char D_9BF240[];
extern unsigned int g_1dfbe80;
extern void D_3441F0(void);
extern void net_netcnfPromptInit(void);

#pragma pack(1)
typedef struct {
    char pad;
    int v;
} Unal;
#pragma pack()

/* save_readFile 0x2FD760, 896 bytes */
int save_readFile(void)
{
    unsigned short ver;
    unsigned char *p = g_1cb0c50;

    if (!save_verifyChecksums(p))
        return 0;
    FUN_00127120(&ver, p + 4, 2);
    if (ver == 0)
        return 0;
    FUN_00127120(D_9BF240, p + 6, 0xC000);
    FUN_00127120(g_9bef90, p + 0xC006, 0x2A8);
    FUN_00127120(g_9bece0, p + 0xC2AE, 0x2A8);
    g_9cb288 = p[0xC556];
    FUN_00127120(g_9cb290, p + 0xC557, 0x1CC24);
    FUN_00127120((void *)&g_9cb280, p + 0x2917B, 7);
    FUN_00127120(&g_gameOpts, p + 0x29182, 11);
    FUN_00127120(&g_9cb268, p + 0x2918D, 4);
    FUN_00127120(g_9cb250, p + 0x29191, 18);
    FUN_00127120(&g_practice, p + 0x291A3, 11);
    FUN_00127120(g_9bec50, p + 0x291AE, 0x2A);
    FUN_00127120(g_9bec90, p + 0x291D8, 0x4A);
    FUN_00127120(&g_9bec80, p + 0x29222, 2);
    FUN_00127120(g_92edf0, p + 0x29224, 0xA0);
    FUN_00127120(g_92ed50, p + 0x292C4, 0xA0);
    FUN_00127120(g_92ee90, p + 0x29364, 0xA0);
    FUN_00127120(g_92ec50, p + 0x29404, 0x78);
    FUN_00127120(g_92ecd0, p + 0x2947C, 0x78);
    FUN_00127120(&g_1dfbea8, p + 0x294F4, 4);
    FUN_00127120(g_9bec40, p + 0x294F8, 6);
    if ((int)(p + 0x294FE) >= (int)g_1cb0c50 + 0x295B8)
        ((Unal *)0)->v = 1;
    return 1;
}

void FUN_002fda10(void)
{
    g_9e9728 = 0;
    FUN_002099d0((void (*)(void))g_92f78c);
}

void FUN_002fda30(void)
{
    g_9e9728 = 0;
    FUN_002099d0(D_3441F0);
}

void FUN_002fda50(void)
{
    g_9e9728 = 0;
    FUN_002099d0(net_netcnfPromptInit);
}

void FUN_002fda70(void)
{
    g_9e9728 = 0;
    FUN_002099d0((void (*)(void))FUN_00300eb0);
}

void FUN_002fda90(void)
{
    (*(volatile unsigned short *)&g_1dfbe90) = (*(volatile unsigned short *)&g_1dfbe90) - 1;
    if ((*(volatile unsigned short *)&g_1dfbe90) != 0)
        FUN_002099d0((void (*)(void))g_1dfbe80);
}
