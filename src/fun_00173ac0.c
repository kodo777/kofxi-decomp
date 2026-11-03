#include "symbols.h"

extern int FUN_00173b30(char *p);
extern void FUN_00160750(char *p);

int FUN_00173ac0(char *p, int n)
{
    int i = 0;
    char *q = p;
    int cnt = n;
    if (cnt > 0) {
        do {
            FUN_00173b30(q);
            FUN_00160750(q + 0x18);
            i++;
            q += 0x28;
        } while (i < cnt);
    }
    return 0;
}
