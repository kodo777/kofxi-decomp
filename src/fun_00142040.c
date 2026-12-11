/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define stage_outcodeFar stage_outcodeFar_shared_h
#include "symbols.h"
#undef stage_outcodeFar

extern unsigned short stage_outcode(void *p);
extern unsigned short cam_outcode(void *p);
extern unsigned short stage_outcodeFar(void *p);

/* FUN_00142040 0x142040, 144 bytes */
unsigned short FUN_00142040(unsigned char *o)
{
    unsigned short code = stage_outcode(o) | cam_outcode(o) | stage_outcodeFar(o);
    if (!(code & 0xf0)) o[0x438] |= 8;
    if (!(code & 0xf)) o[0x438] |= 0x10;
    return code;
}
