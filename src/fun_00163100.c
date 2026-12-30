#include "symbols.h"

extern unsigned char D_361DF0[][4];
extern int file_loadCharResStep(int);

/* actor_loadPartnerCharaStep 0x163100, 80 bytes */
/* desc: Looks up the character's partner entry b in D_361DF0 and polls its async character resource load (file_loadCharResStep), returning
 * 1 when done or when there is no partner. */
int actor_loadPartnerCharaStep(int a, unsigned char b)
{
    unsigned char v = D_361DF0[a][b * 2];
    if (v != 0xff) {
        return file_loadCharResStep(v) != 0;
    }
    return 1;
}
