#include "symbols.h"

typedef struct E {
    char name[0x20];
    char name2[0x20];
    int f40, f44, f48, f4c, f50, f54;
    int f58;
    char pad[0x118 - 0x5c];
} E;

extern E *g_3d4070;
extern char s_9e9550[];
extern void *FUN_00127120(void *d, const void *s, int n);
extern int FUN_00129e28(const char *a, const char *b);
extern void FUN_0020d6c0(void *a, void *b);
extern void FUN_0034bb50(char *dst, char **pp);

/* FUN_0034bde0 0x34BDE0, 448 bytes */
void FUN_0034bde0(int n, int *s)
{
    char *sp;

    FUN_00127120(g_3d4070[n].name, (char *)s + 4, 0x20);
    FUN_00127120(g_3d4070[n].name2, (char *)s + 0x24, 0x20);
    if (FUN_00129e28(g_3d4070[n].name2, s_9e9550) == 0) {
        g_3d4070[n].f50 = 1;
    } else {
        g_3d4070[n].f50 = 0;
    }
    g_3d4070[n].f40 = *s;
    sp = (char *)s + 0x44;
    FUN_0034bb50((char *)&g_3d4070[n] + 0xf8, &sp);
    sp++;
    g_3d4070[n].f48 = str_nextInt(&sp);
    sp++;
    g_3d4070[n].f4c = str_nextInt(&sp);
    FUN_0020d850((short *)((char *)&g_3d4070[n] + 0x78), g_3d4070[n].f40);
    FUN_0020d6c0(&g_3d4070[n].f58, g_3d4070[n].name2);
    FUN_0020d850((short *)((char *)&g_3d4070[n] + 0xb8), g_3d4070[n].f48);
    FUN_0020d850((short *)((char *)&g_3d4070[n] + 0xd8), g_3d4070[n].f4c);
    FUN_0020d790(3, (unsigned short *)((char *)&g_3d4070[n] + 0x98), (unsigned char *)((char *)&g_3d4070[n] + 0xf8));
}
