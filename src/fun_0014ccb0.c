#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned char g_9bdaf8;
extern unsigned char D_35E380[];

/* snd_getStageTeamBgmId 0x14CCB0, 368 bytes */
/* desc: Returns the BGM id chosen from the opposing side's team characters and the stage, which is 0 when the caller should use
 * its own table. */
unsigned char snd_getStageTeamBgmId(void)
{
    int i;
    int s = 1;
    unsigned char *p;
    unsigned char a, b, c;

    if ((g_9bdb10 & 3) == 3) {
        for (i = 0; i < 4; i++) {
            if (g_sides[i].b0a == 1 && (g_9bdaf8 & (1 << i))) {
                s = i;
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (g_sides[i].b0a != 1) {
                s = i;
                break;
            }
        }
    }
    p = (unsigned char *)((char *)&g_sides[0].member[0].m01 + s * 0x248);
    a = p[0];
    b = p[0x20];
    c = p[0x40];
    if ((unsigned)(g_stageId - 15) < 2) {
        if (a == 0x12 || b == 0x12 || c == 0x12) return 0x25;
        if (a == 8 || b == 8 || c == 8) return 0x29;
    }
    return D_35E380[p[g_sides[s].b03 << 5]];
}
