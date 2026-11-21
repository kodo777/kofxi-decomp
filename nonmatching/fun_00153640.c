/* NON-MATCHING best attempt: best 98.0%: entry as LSB-first bitfield struct {unsigned off:24; unsigned type:8;}, off = e[1].off hoisted before switch((unsigned char)(((unsigned int *)e)[1] >> 24)) gives target dsll32/dsrl32 8 + srl/andi and s1/s2 regs (92->98%); left: i=0 (daddu s3,zero,zero) scheduled before lw s2 instead of in beqz delay slot; next try while/do-while loop shape, i=0 placement/decl order. a4 vs t0 is only objdiff naming (same encoding). Local struct copy spilled to stack (worse) */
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
    FUN_001a40d0(buf, g_92ef58, 0x380000);
    FUN_0032c890(4, g_92ef58);
    g_92ef70 = FUN_0032c8b0(4, 0);
    g_92ef68 = FUN_0032c8b0(4, 1);
    if (g_stageId == 4) {
        g_92ef60 = FUN_0032c8b0(4, 2);
    } else {
        g_92ef60 = 0;
    }
    base = (char *)g_92ef70;
    n = *(unsigned int *)base;
    e = (Entry153640 *)base;
    for (i = 0; i < n; i++) {
        off = e[1].off;
        switch ((unsigned char)(((unsigned int *)e)[1] >> 24)) {
        case 0: g_92ef88 = base + off; break;
        case 1: g_92ef80 = base + off; break;
        case 2: g_92ef78 = (unsigned short *)(base + off); break;
        case 3: FUN_003225e0(base, 3, s_35e7b8, 1, 256); break;
        }
        e++;
    }
    return 1;
}
