#include "symbols.h"

extern unsigned char D_361DF0[][4];
extern void file_loadCharResNow(int);

/* actor_loadPartnerChara 0x163150, 80 bytes */
/* desc: Looks up the character's partner entry b in D_361DF0 and loads its character resources synchronously (file_loadCharResNow),
 * returning 1 if a partner exists. */
int actor_loadPartnerChara(int a, unsigned char b)
{
    unsigned char v = D_361DF0[a][b * 2];
    if (v != 0xff) {
        file_loadCharResNow(v);
        return 1;
    }
    return 0;
}
