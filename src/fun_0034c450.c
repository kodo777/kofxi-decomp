#include "symbols.h"

struct Ent34c450 {
    char pad0[0x10];
    char name[0x64];
};

extern struct Ent34c450 g_1dedddc0[];
extern void FUN_0034bde0(int n, char *s);
extern void FUN_0034bc30(int n, char *s);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_0034c4e0(void);

/* FUN_0034c450 0x34C450, 144 bytes */
void FUN_0034c450(void)
{
    struct Ent34c450 *p = g_1dedddc0;
    int i;

    if (g_1dfbe90 == 1) {
        for (i = 0; i < 10; i++) {
            FUN_0034bde0(i + 10, p[i].name);
        }
    } else {
        for (i = 0; i < 10; i++) {
            FUN_0034bc30(i + 10, p[i].name);
        }
    }
    FUN_002099d0(FUN_0034c4e0);
}
