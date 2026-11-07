#include "symbols.h"

extern char g_nodes307c60[];
extern char g_nodes2_307c60[];
extern void FUN_0030b980(int a, char *b);

/* FUN_0030ba60 0x30BA60, 192 bytes */
void FUN_0030ba60(int a)
{
    char *p;
    unsigned int n;
    p = g_nodes307c60;
    if (*(int *)g_nodes2_307c60 != 0) {
        do {
            FUN_0030b980(a, p);
            if ((*(unsigned int *)(*(char **)(p + 0x10) + 0x24) & 0x10000000) == 0) {
                n = *(unsigned int *)(p + 0xb0) + 1;
                *(unsigned int *)(p + 0xb0) = n;
                if (n >= *(unsigned int *)(*(char **)(p + 0x10) + 0x134)) {
                    unsigned int *q;
                    *(unsigned int *)(p + 0xb0) = 0;
                    q = (unsigned int *)(*(char **)(p + 0x10) + 0x24);
                    if (*q & 0x20000000)
                        *q |= 0x10000000;
                }
            }
            p += 0xc0;
        } while (*(int *)(p + 0x10) != 0);
    }
}
