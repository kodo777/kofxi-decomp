#include "symbols.h"

extern int g_92ef58;
extern char s_3dd118[];
extern char s_3dd150[];
extern void debug_nameStub(char *s);
extern void FUN_003225e0();

/* stage_load 0x1543F0, 656 bytes */
/* desc: loads "BG\BG%02i.BCC" or "BG_BIN\KOF_%02i.BIN" for the given stage and sets up its data pointers */
void stage_load(signed char stage)
{
    char buf[64];
    int blk;
    unsigned int n;
    unsigned int i;
    unsigned int *tbl;
    unsigned int *p;
    unsigned int w;
    unsigned int off;
    unsigned int t;

    file_freeExtraBlocks();
    if (g_9bda20 != 0) {
        blk = g_1d31e50;
        g_1d31e50 = 0;
        stage_clearModelBufferPtr();
    } else {
        if (g_92ef58 != 0) {
            blk = g_92ef58;
            g_92ef70 = 0;
            g_92ef88 = 0;
            g_92ef80 = 0;
            g_92ef78 = 0;
        }
        file_freeResGroup(2);
        debug_nameStub(s_35e7b8);
        debug_nameStub(s_35e7c0);
    }
    g_stageId = stage;
    if (g_stageId < 9) {
        FUN_001297c8(buf, s_3dd118, g_stageId);
        g_92ef58 = blk;
        file_loadCompressedDataSync(buf, blk, 0x380000);
        file_setPackSlot(4, g_92ef58);
        g_92ef70 = file_getPackEntry(4, 0);
        g_92ef68 = file_getPackEntry(4, 1);
        if (g_stageId == 4) {
            g_92ef60 = file_getPackEntry(4, 2);
        } else {
            g_92ef60 = 0;
        }
        tbl = (unsigned int *)g_92ef70;
        n = *tbl;
        i = 0;
        if (n != 0) {
            p = tbl;
            do {
                w = p[1];
                off = w & 0xffffff;
                t = (w >> 24) & 0xff;
                switch (t) {
                case 0:
                    g_92ef88 = (char *)tbl + off;
                    break;
                case 1:
                    g_92ef80 = (char *)tbl + off;
                    break;
                case 2:
                    g_92ef78 = (unsigned short *)((char *)tbl + off);
                    break;
                case 3:
                    director_rewindToBankBase();
                    FUN_003225e0(tbl, 3, s_35e7b8, 1, 0x100);
                    break;
                }
                i += 1;
                p += 1;
            } while (i < n);
        }
        g_9bda20 = 0;
    } else {
        gfx_setFadeColors(0, 0, 0);
        FUN_001297c8(buf, s_3dd150, g_stageId - 8);
        g_1d31e50 = blk;
        file_loadDataSync(buf, blk);
        stage_parseModelData();
        g_9bda20 = 1;
    }
}
