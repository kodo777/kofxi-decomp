/* NON-MATCHING best attempt: best 99.8%: manual guard if (n != 0) { i = 0; do {...; e++; i++;} while (i < n); } with e = base set before n = *base puts i=0 in the beqz delay slot (98->99.8%); left: move s1,s2 (e=base) is scheduled before move s3,zero; target has i=0 first. Tried: e = base inside the if after i=0 (98%, extra nop), i=0 before the if (98%), e[i+1] indexing (worse), e declared before n/i (regs shift, worse). Next: permuter, or e = base after the if condition via a different temp. a4 vs t0 is objdiff naming only */
#include "symbols.h"

void FUN_003225e0();
extern char s_3dd118[];

typedef struct {
    unsigned int off : 24;
    unsigned int type : 8;
} Entry153640;

extern int g_92ef58;

/* FUN_00153640 0x153640, 400 bytes */
int FUN_00153640(void)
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
    e = (Entry153640 *)base;
    n = *(unsigned int *)base;
    if (n != 0) {
        i = 0;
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
