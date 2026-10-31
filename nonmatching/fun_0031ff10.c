/* NON-MATCHING best attempt: best 98.3%: code matches (r=0; i=0; int *p=tbl order, tbl[5]={0,2,1,4,3}); only reloc names differ. Image not identical: 0x3D0A00 is .data (<0x3D4700) and the 20-byte local tbl overflows the 16-byte range given to start (0x3d0a00-0x3d0a10). Retry with a wider/different .data range (cfiles.tsv edit needed), e.g. 0x3d0a00 0x3d0a20 and check the neighbouring data */
#include "symbols.h"

/* FUN_0031ff10 0x31FF10, 128 bytes */
int FUN_0031ff10(int x)
{
    int r = 0;
    int tbl[5] = { 0, 2, 1, 4, 3 };
    int i = 0;
    int *p = tbl;
    do {
        if (x == *p) {
            r = i;
            break;
        }
        i++;
        p++;
    } while (i < 5);
    return r;
}
