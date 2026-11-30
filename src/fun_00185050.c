#include "symbols.h"
#include "scene.h"

extern void side_directorRequestNextPhase(int a);

/* side_directorCheckNextPhase 0x185050, 592 bytes */
/* desc: Requests the director's next phase when the current member's state and knockouts allow it. */
int side_directorCheckNextPhase(int a)
{
    unsigned char *t = *(unsigned char **)(a + 16);
    unsigned char kind;
    int i, n, k;

    if (!(g_1d4d918 & 0x30000))
        return 0;
    k = g_sides[*t].b03;
    kind = t[k + 4];
    if (g_1d4d918 & 0x10000) {
        if (*(unsigned char *)(g_sides[*t].memberPtr[g_sides[*t].b28][4] + 0x4f0) & 0x80) {
            n = g_sides[*t].b05;
            for (i = 1; i < n; i++) {
                if (!(*(unsigned char *)(g_sides[*t].memberPtr[(&g_sides[*t].b28)[i]][4] + 0x4f0) & 0x80))
                    return 0;
            }
        }
    }
    if (kind == 9) {
        if (g_settings.playStyle == 0) {
            if (*(unsigned char *)(g_sides[*t].memberPtr[g_sides[*t].b28][4] + 0x4f0) & 0x80) {
                n = g_sides[*t].b05;
                for (i = 1; i < n; i++) {
                    if (!(*(unsigned char *)(g_sides[*t].memberPtr[(&g_sides[*t].b28)[i]][4] + 0x4f0) & 0x80))
                        return 0;
                }
            }
        }
        side_directorRequestNextPhase(a);
        return 1;
    } else if (kind == 2) {
        int o = g_sides[*t].memberPtr[k][4];
        if (*(unsigned short *)(o + 0xec) == 0 &&
            *(unsigned short *)(o + 0xea) == g_sides[*t].member[k].m01) {
            side_directorRequestNextPhase(a);
            return 1;
        }
    }
    return 0;
}
