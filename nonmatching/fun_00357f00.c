/* NON-MATCHING best attempt: best 43.8%: g_9e9718 |= (0x3FFF ^ g_9bec80) & 0x3FFF (u16). Target keeps 0x3fff in a2 (xor, andi 0xffff, andi 0x3fff); CW always folds to xori. Tried casts, short/int mask locals, ~g&0x3FFF (nor, 43.8%), static inline u16 helper (gets andi 0xffff, still xori, 40.4%), 0x3FFFLL (40.4%). Untried: volatile/global mask, asm-like reg constant via a 2nd use. */
/* NON-MATCHING best attempt: best 43.8% (plain (0x3FFF^g_9bec80)&0x3FFF). CW folds const into xori; target keeps 0x3fff in reg (daddiu a2) with xor, andi 0xffff, andi 0x3fff. Tried casts, local short/int mask var: all fold to xori.
 * Retry 2 (40.4%-43.8%): ~g&0x3FFF -> nor+andi (43.8%); static inline flip(u16 v, u16|int m) returning u16 gets the andi 0xffff but still xori (40.4%); 0x3FFFLL ^ g (40.4%). */
#include "symbols.h"

/* FUN_00357f00 0x357F00, 48 bytes */
void FUN_00357f00(void)
{
    int m = 0x3FFF;
    unsigned short v = m ^ g_9bec80;
    g_9e9718 |= v & m;
}
