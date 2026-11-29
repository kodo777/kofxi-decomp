#include "symbols.h"

/* director_spriteOpStartQuadEffect 0x3288A0, 128 bytes */
typedef struct { unsigned short a, b, c, d; } In3288a0;
typedef struct {
    char pad0[2];
    unsigned short u2;
    unsigned short u4;
    char pad6[2];
    unsigned int u8;
    char pad[200];
    unsigned short ud4;
} Out3288a0;

/* desc: Sprite opcode that starts the quad-effect draw mode with a kind, colour and parameter. */
int director_spriteOpStartQuadEffect(In3288a0 *in, Out3288a0 *out)
{
    director_spriteStopChild(out);
    out->ud4 &= 0xf87f;
    out->ud4 |= 0x100;
    out->u4 = in->a;
    out->u8 = (in->b << 16) | in->c;
    out->u2 = in->d;
    return 4;
}
