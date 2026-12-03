#include "symbols.h"

extern signed char g_35c4a0[11][3];   /* 0x35C4A0 */
extern unsigned short g_415ae0[9][4][3];             /* 0x132240 */
float rand_unitFloat(void);             /* 0x19F120 */

/* menu_buildRandomTeams 0x130980, 512 bytes */
/* desc: fills the g_415ae0 table with random non-repeating picks from the 11 preset teams */
void menu_buildRandomTeams(int arg)
{
    signed char sel = -1;
    char used[21];
    char *p;
    int i, n, k, j;

    menu_clearRandomTeamWork();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 21; j += 7)
            for (k = 0; k < 7; k++)
                used[j + k] = 0;
        for (j = 0; j < 9; j++) {
            unsigned char r = (int)(11.0f * rand_unitFloat());
            for (n = 0; n < 11; n++) {
                unsigned char idx = (r + n) % 11;
                int ok = 1;
                for (k = 0; k < i; k++) {
                    if (g_35c4a0[idx][0] == g_415ae0[j][k][0])
                        ok = 0;
                }
                if (ok && used[idx] == 0) {
                    sel = idx;
                    used[idx] = 1;
                    break;
                }
            }
            if (sel == -1)
                sel = r;
            g_415ae0[j][i][0] = g_35c4a0[sel][0];
            g_415ae0[j][i][1] = g_35c4a0[sel][1];
            g_415ae0[j][i][2] = g_35c4a0[sel][2];
        }
    }
}
