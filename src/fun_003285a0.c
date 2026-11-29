#include "symbols.h"

/* fun_003285a0 0x3285A0, 96 bytes */
/* desc: Sprite opcode that switches to animation draw mode with a starting frame and playback mode. */
int director_spriteOpPlayAnim(unsigned short *src, unsigned short *dst)
{
    director_spriteStopChild(dst);
    dst[0x6a] &= 0xf87f;
    dst[0x6a] |= 0x80;
    dst[0] = src[0];
    dst[1] = src[1];
    return 2;
}
