#include "symbols.h"

extern unsigned char D_361DF0[][4];
extern void FUN_0018ea60(int);

/* actor_loadPartnerChara 0x163150, 80 bytes */
/* desc: Looks up the character's partner entry b in D_361DF0 and loads its character resources synchronously (FUN_0018ea60),
 * returning 1 if a partner exists. */
int actor_loadPartnerChara(int a, unsigned char b)
{
    unsigned char v = D_361DF0[a][b * 2];
    if (v != 0xff) {
        FUN_0018ea60(v);
        return 1;
    }
    return 0;
}
