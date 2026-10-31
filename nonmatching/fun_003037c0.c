/* NON-MATCHING best attempt: best 99.6%: image byte-identical, only diff is reloc symbol: target uses separate symbol D_01D11544 for the short at 0x1D11544; declaring it separately changes scheduling (addu order, 92.9%). Tried lim local, swapped compare, split symbol as struct/array, store order */
#include "symbols.h"

int FUN_003037c0(char *a, short b) {
    unsigned short n = (unsigned short)g_1d11530;
    if ((int)n < 256) {
        unsigned lim = *(unsigned *)(*(char **)(a + 4) + 4);
        if (lim > (unsigned)*(short *)(a + 0x80)) {
            g_1d11540[n].a = (int)a;
            g_1d11540[n].b = b;
            g_1d11530 = n + 1;
            return 1;
        }
    }
    return 0;
}
