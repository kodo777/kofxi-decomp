#include "symbols.h"

struct Ent34c9f0 {
    char pad0[0x10];
    char name[0x64];
};

extern struct Ent34c9f0 g_1dedddc0[];
extern void FUN_0034c750(int n, char *s);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_0034ca50(void);

/* FUN_0034c9f0 0x34C9F0, 96 bytes */
void FUN_0034c9f0(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        FUN_0034c750(i + 10, g_1dedddc0[i].name);
    }
    FUN_002099d0(FUN_0034ca50);
}
