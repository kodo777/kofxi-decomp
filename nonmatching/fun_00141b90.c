/* NON-MATCHING best attempt: no new gain: single short* /char* pointer forms, direct p+0x3F0 CSE, and moving b/i=0 assignment all keep the a1/a2 pointer swap and prologue schedule (92.6-94.4%). */
/* NON-MATCHING best attempt: best 94.4%: loop through a separate 'short *s = (short *)b; s[i + 18] = 0' fixed the remainder addu operand order (94.3 -> 94.4). Left: b (p+0x3F0) is a code-generator temp n39 created after the loop induction var @27, so b=a1/ptr=a2 vs target b=a2/ptr=a1 (colorsolve: only that one constraint left), plus move a3,zero scheduled before the sb. No change from: b assigned first, s before b, i*2+b+0x24 form, register b, p += 0x3F0 reused as b, s = b+0x24 with s[i], decl order s first. Worse: opt_propagation off, opt_common_subs off, static inline helper (fully folds to a0 offsets), i=0 in the for. Next: permuter on this form; find a way to make p+0x3F0 a CSE temp (@NN) created before the induction var */
#include "symbols.h"

/* FUN_00141b90 0x141B90, 224 bytes */
void FUN_00141b90(char *p)
{
    unsigned short c = 0xFFFF;
    char *b;
    short *s;
    int i;

    b = p + 0x3F0;
    s = (short *)b;
    i = 0;
    *(unsigned short *)(p + 0xF2) = c;
    *(char *)(p + 0x438) = 3;
    *(int *)(p + 0x3F8) = 0;
    *(int *)(p + 0x3FC) = 0;
    *(short *)(p + 0x42E) = 0;
    *(short *)(p + 0x430) = 0;
    *(short *)(p + 0x432) = 0;
    *(short *)(p + 0x434) = 0;
    *(short *)(p + 0x436) = 0;
    for (; i < 13; i++) {
        s[i + 18] = 0;
    }
    *(int *)(b + 0x20) = 0;
    *(short *)(b + 0x7C) = 0;
    *(short *)(b + 0x4C) = 0;
    *(short *)(b + 0x4E) = 0;
    *(short *)(b + 0x50) = 0;
    *(short *)(b + 0x52) = 0;
    *(short *)(b + 0x54) = 0;
    *(short *)(b + 0x56) = 0;
    *(short *)(b + 0x58) = 0;
    *(short *)(b + 0x5A) = 0;
    *(short *)(b + 0x5C) = 0;
    *(short *)(b + 0x5E) = 0;
    *(short *)(b + 0x60) = 0;
    *(short *)(b + 0x62) = 0;
    *(short *)(b + 0x64) = 0;
    *(short *)(b + 0x66) = 0;
    *(short *)(b + 0x68) = 0;
    *(short *)(b + 0x6A) = 0;
    *(short *)(b + 0x6C) = 0;
    *(short *)(b + 0x6E) = 0;
    *(short *)(b + 0x70) = 0;
    *(short *)(b + 0x72) = 0;
    *(short *)(b + 0x74) = 0;
    *(short *)(b + 0x76) = 0;
    *(short *)(b + 0x78) = 0;
    *(short *)(b + 0x7A) = 0;
}
