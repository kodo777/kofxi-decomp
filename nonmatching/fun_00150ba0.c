/* NON-MATCHING best attempt: best 91.3% (was 77.5%): c=n; r=0.01f*c+v; n++; return r (store after float math: +14%) and strided field addressing *(T*)((char*)&g_92f144[0].n[1]+idx*0x18) (same for v[1]) so the +1/+4 sits in the lui/addiu base like target (a0 shared by lbu/reload/sb). Left (both branches, 2 words each, the 4-word length gap): post-colouring scheduler fills the mtc1-zero->adda.s hazard slot with the sb (n++ store), target keeps the nop and does adda; sb; madd. Under the b198 rule the sb is ready and adda is not (mtc1 latency), so target's sb must depend on adda/the f-reg chain or be issued after it in another block/statement; operand order v+0.01f*c changed nothing. Next: no volatile on n with explicit reload via pointer, n++ after return value in a float global/inline helper, opt_propagation off, no_branch_likely */
#include "symbols.h"

/* FUN_00150ba0 0x150BA0, 288 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
float FUN_00150ba0(unsigned char idx, int sel)
{
    unsigned int c;
    float r;
    if (sel) {
        c = *(volatile unsigned char *)((char *)&g_92f144[0].n[1] + idx * 0x18);
        r = *(float *)((char *)&g_92f13c[0].v[1] + idx * 0x18) + 0.01f * c;
        (*(volatile unsigned char *)((char *)&g_92f144[0].n[1] + idx * 0x18))++;
        return r;
    }
    c = g_92f144[idx].n[0];
    r = g_92f13c[idx].v[0] + 0.01f * c;
    g_92f144[idx].n[0]++;
    return r;
}
#pragma pop
