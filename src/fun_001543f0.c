#include "symbols.h"

extern int g_92ef58;
extern char s_3dd118[];
extern char s_3dd150[];
extern void FUN_00322a70(void);
extern void FUN_0018f2b0(int);
extern void FUN_0019f300(char *s);
extern void FUN_00309730(void);
extern void FUN_00322180(void);
extern void FUN_003225e0();

/* FUN_001543f0 0x1543F0, 656 bytes */
void FUN_001543f0(signed char stage)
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

    FUN_00322a70();
    if (g_9bda20 != 0) {
        blk = g_1d31e50;
        g_1d31e50 = 0;
        FUN_00309730();
    } else {
        if (g_92ef58 != 0) {
            blk = g_92ef58;
            g_92ef70 = 0;
            g_92ef88 = 0;
            g_92ef80 = 0;
            g_92ef78 = 0;
        }
        FUN_0018f2b0(2);
        FUN_0019f300(s_35e7b8);
        FUN_0019f300(s_35e7c0);
    }
    g_stageId = stage;
    if (g_stageId < 9) {
        FUN_001297c8(buf, s_3dd118, g_stageId);
        g_92ef58 = blk;
        FUN_001a40d0(buf, blk, 0x380000);
        FUN_0032c890(4, g_92ef58);
        g_92ef70 = FUN_0032c8b0(4, 0);
        g_92ef68 = FUN_0032c8b0(4, 1);
        if (g_stageId == 4) {
            g_92ef60 = FUN_0032c8b0(4, 2);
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
                    FUN_00322180();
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
        FUN_001a3db0(buf, blk);
        FUN_00309710();
        g_9bda20 = 1;
    }
}
