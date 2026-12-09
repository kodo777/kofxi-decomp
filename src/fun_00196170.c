#include "symbols.h"

extern unsigned int g_9bd170;
extern unsigned char g_9bd078;
extern struct { char pad0[0xea]; unsigned short fea; unsigned short fec; char pad1[9]; unsigned char ff7; char pad2[0x398]; unsigned int f490; } *g_9bd188;
extern struct { char pad[0x8c]; unsigned char f8c; } *g_9bd148;

/* desc: Box check handler passing kinds outside 15-28, with state bits 0xC00 clear and attack parameter bit 4 set, if actor bit
 * 0x2000 is clear or box bit 0x80 is clear and the anim attribute has any of bits 0x70. */
int actor_boxCheckP4OnNo2000OrAttr70F80Off(int a0, int a1)
{
    if (g_9bd170 & 0xc00) {
        return -1;
    }
    if (((((a1 & 0xff) - 15) & 0xff) > 13) && (g_9bd078 & 4)) {
        if (!(g_9bd188->f490 & 0x2000)) {
            return 0;
        }
        if (!(g_9bd148->f8c & 0x80)) {
            if ((unsigned char)(actor_getAnimAttrType(g_9bd188->fea, g_9bd188->ff7, g_9bd188->fec) & 0xf0) & 0x70) {
                return 0;
            }
        }
    }
    return -1;
}
