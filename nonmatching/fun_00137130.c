/* NON-MATCHING best attempt: image byte-identical (99.6%) using g_9bdb50 indexing, but objdiff names relocs D_009BDB51/52; declaring those as separate symbols (calib/symbols.tsv) changes scheduling/reg alloc of lui/addiu (a0/v1 swap). Needs a way to get the symbol names without perturbing order. */
#include "symbols.h"

extern unsigned char g_92f35a;
extern unsigned char D_009BDB51[];
extern unsigned char D_009BDB52[];
extern unsigned char FUN_0013b150(unsigned short arg0);
extern unsigned char FUN_0013b010(unsigned char a, unsigned char b);

/* FUN_00137130 0x137130, 304 bytes */
void FUN_00137130(int arg0, int arg1)
{
    int i;
    unsigned char *p;
    unsigned char *q;
    unsigned char v;

    if (g_92f35a == 0) {
        D_009BDB51[arg0 * 0x248] = 0;
    } else {
        D_009BDB51[arg0 * 0x248] = 0xFF;
    }
    p = g_9bdb50 + arg0 * 0x248;
    D_009BDB52[arg0 * 0x248] = 0;
    p[0x151] = 0xFF;
    p[0x150] = 0xFF;
    p[0x171] = 0xFF;
    p[0x170] = 0xFF;
    p[0x191] = 0xFF;
    p[0x190] = 0xFF;
    for (i = 0; i < 3; i++) {
        p[0x14C] = 0;
        q = p + 0x14C;
        if (i != 0) {
            q[4] = arg1;
            q[5] = 0;
            q[6] = 0;
        } else {
            q[4] = arg1;
            q[5] = 0xFF;
            v = FUN_0013b150(0x100);
            v = FUN_0013b010(arg1, v);
            q[5] = v;
            q[6] = v;
        }
        p += 0x20;
    }
}
