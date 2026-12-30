#include "symbols.h"

void FUN_003225e0();
extern char s_3dd118[];

typedef struct {
    unsigned int off : 24;
    unsigned int type : 8;
} Entry153640;

extern int g_92ef58;

/* stage_loadBccData 0x153640, 400 bytes */
/* desc: Loads and decompresses the BG\BGnn.BCC file of the current stage into pack slot 4 and sets the stage data pointers from
 * its entries. */
int stage_loadBccData(void)
{
    char buf[32];
    unsigned int n, i;
    char *base;
    Entry153640 *e;
    unsigned int off;

    FUN_001297c8(buf, s_3dd118, g_stageId);
    g_92ef58 = heap_allocFirstFit64(0x380000);
    file_loadCompressedDataSync(buf, g_92ef58, 0x380000);
    file_setPackSlot(4, g_92ef58);
    g_92ef70 = file_getPackEntry(4, 0);
    g_92ef68 = file_getPackEntry(4, 1);
    if (g_stageId == 4) {
        g_92ef60 = file_getPackEntry(4, 2);
    } else {
        g_92ef60 = 0;
    }
    base = (char *)g_92ef70;
    n = *(unsigned int *)base;
    i = 0;
    if (n != 0) {
        e = (Entry153640 *)base;
        do {
            off = e[1].off;
            switch ((unsigned char)(((unsigned int *)e)[1] >> 24)) {
            case 0: g_92ef88 = base + off; break;
            case 1: g_92ef80 = base + off; break;
            case 2: g_92ef78 = (unsigned short *)(base + off); break;
            case 3: FUN_003225e0(base, 3, s_35e7b8, 1, 256); break;
            }
            e++;
            i++;
        } while (i < n);
    }
    return 1;
}
