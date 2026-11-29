/* NON-MATCHING best attempt: best 98.8%: u16 callee returns plus one expression (u16 code = a | b | far); only the result register differs (ours v1 then a0, target keeps it in v0). No gain from: int s then u16 code from far or s (98.6), code from far then or-assign s (95.5), static inline helper returning u16 (98.8), int code with u16 cast (98.8); parked retry 2026-11-27: opt_common_subs off (worse, extra andi), split code=a|b; code=far|code (worse, extra andi), static inline setflags(o, u16 code) taking the OR as argument (98.8), short* param like the callees (98.8), opt_dead_assignments off (98.8) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define stage_outcodeFar stage_outcodeFar_shared_h
#include "symbols.h"
#undef stage_outcodeFar

extern unsigned short stage_outcode(void *p);
extern unsigned short cam_outcode(void *p);
extern unsigned short stage_outcodeFar(void *p);

/* FUN_00142040 0x142040, 144 bytes */
void FUN_00142040(unsigned char *o)
{
    unsigned short code = stage_outcode(o) | cam_outcode(o) | stage_outcodeFar(o);
    if (!(code & 0xf0)) o[0x438] |= 8;
    if (!(code & 0xf)) o[0x438] |= 0x10;
}
