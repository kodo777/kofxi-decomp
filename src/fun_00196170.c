#include "symbols.h"

extern unsigned int g_9bd170;
extern unsigned char g_9bd078;
extern struct { char pad0[0xea]; unsigned short fea; unsigned short fec; char pad1[9]; unsigned char ff7; char pad2[0x398]; unsigned int f490; } *g_9bd188;
extern struct { char pad[0x8c]; unsigned char f8c; } *g_9bd148;
extern unsigned char FUN_00164b90(unsigned short, unsigned char, unsigned short);

int FUN_00196170(int a0, int a1)
{
    if (g_9bd170 & 0xc00) {
        return -1;
    }
    if (((((a1 & 0xff) - 15) & 0xff) > 13) && (g_9bd078 & 4)) {
        if (!(g_9bd188->f490 & 0x2000)) {
            return 0;
        }
        if (!(g_9bd148->f8c & 0x80)) {
            if ((unsigned char)(FUN_00164b90(g_9bd188->fea, g_9bd188->ff7, g_9bd188->fec) & 0xf0) & 0x70) {
                return 0;
            }
        }
    }
    return -1;
}
