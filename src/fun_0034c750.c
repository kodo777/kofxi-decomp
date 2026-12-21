#include "symbols.h"

typedef struct NetEnt {
    int a;
    int b;
    char n1[0x20];
    char n2[0x20];
    short c[0x10];
    unsigned short d[0x10];
    unsigned short e[0x10];
    unsigned short f[0x10];
} NetEnt;

extern NetEnt *g_3d4080;
extern char g_3d8a70[];
void FUN_0020d730(unsigned short *dst, char *src);
void FUN_0034bb50(char *dst, char **pp);

/* FUN_0034c750 0x34C750, 288 bytes */
void FUN_0034c750(int idx, int *p)
{
    char *q;

    g_3d4080[idx].b = p[0];
    q = (char *)(p + 17);
    g_3d4080[idx].a = str_nextInt(&q) - 1;
    FUN_0034bb50(g_3d4080[idx].n1, &q);
    FUN_0034bb50(g_3d4080[idx].n2, &q);
    FUN_0020d850(g_3d4080[idx].c, g_3d4080[idx].b);
    FUN_0020d730(g_3d4080[idx].d, g_3d8a70 + g_3d4080[idx].a * 0x14);
    FUN_0020d790(2, g_3d4080[idx].e, (unsigned char *)g_3d4080[idx].n1);
    FUN_0020d790(2, g_3d4080[idx].f, (unsigned char *)g_3d4080[idx].n2);
}
