/* NON-MATCHING best attempt: 96.7%: __int128 *dst,*src; *dst=*src gives lq/sq but temp is v1 not a2. Tried long long struct (ld/sd), struct{__int128}, local temp, unsigned __int128 (all v1), float4 struct (lwc1). Untried: extra unused param, other 128-bit type */
#include "symbols.h"

/* FUN_0030ba50 0x30BA50, 16 bytes */
void FUN_0030ba50(__int128 *dst, __int128 *src)
{
    *dst = *src;
}
