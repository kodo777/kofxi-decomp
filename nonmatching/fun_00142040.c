/* NON-MATCHING best attempt: best 98.6%: only register allocation differs (far result masked into v1/a0 instead of reusing v0); tried u16/int return types, temp split, operand order, m2c-verbatim */
#include "symbols.h"

extern int stage_outcode(void *p);
extern int cam_outcode(void *p);
extern int stage_outcodeFar(void *p);

/* FUN_00142040 0x142040, 144 bytes */
void FUN_00142040(unsigned char *o)
{
    int s1;
    int s1b;
    int v0;
    s1 = stage_outcode(o) & 0xffff;
    s1b = s1 | (cam_outcode(o) & 0xffff);
    v0 = ((stage_outcodeFar(o) & 0xffff) | s1b) & 0xffff;
    if (!(v0 & 0xf0)) o[0x438] |= 8;
    if (!(v0 & 0xf)) o[0x438] |= 0x10;
}
