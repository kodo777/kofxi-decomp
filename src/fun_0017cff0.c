#include "symbols.h"


/* scene_NameEntryInsertRecord 0x17CFF0, 624 bytes */
/* desc: Shifts the ranking tables down and inserts the side's new record at its rank. */
void scene_NameEntryInsertRecord(unsigned char id)
{
    int off = id * 0x248;
    unsigned char *p = (unsigned char *)((char *)&g_sides[0].member[0].m01 + off);
    short x = p[0];
    short y = p[0x20];
    short z = p[0x40];
    int wa = *(int *)((char *)&g_sides[0].i44 + off);
    unsigned short wb = *(unsigned short *)((char *)&g_sides[0].h14 + off);
    int hi = g_9bb828[id];
    int lo = g_9bb820[id];
    unsigned char *f = &g_9bda58[id];
    int j;
    RankRow *a;
    RankRowShort *b;
    if (*f & 1) {
        if (g_gameMode == 4)
            a = g_92edf0;
        else if (g_gameMode == 2)
            a = g_92ed50;
        else
            a = g_92ee90;
        for (j = 9; j > -1; j--) {
            if (j < 9 && j >= 0) {
                a[j + 1].chara[0] = a[j].chara[0];
                a[j + 1].chara[1] = a[j].chara[1];
                a[j + 1].chara[2] = a[j].chara[2];
                a[j + 1].initials[0] = a[j].initials[0];
                a[j + 1].initials[1] = a[j].initials[1];
                a[j + 1].initials[2] = a[j].initials[2];
                a[j + 1].initials[3] = 0;
                a[j + 1].score = a[j].score;
            }
            if (j == hi)
                break;
        }
        a[hi].chara[0] = x;
        a[hi].chara[1] = y;
        a[hi].chara[2] = z;
        a[hi].initials[0] = 32;
        a[hi].initials[1] = 32;
        a[hi].initials[2] = 32;
        a[hi].initials[3] = 32;
        a[hi].score = wa;
    }
    if (*f & 2) {
        if (g_gameMode == 6)
            b = g_92ec50;
        else
            b = g_92ecd0;
        for (j = 9; j > -1; j--) {
            if (j < 9 && j >= 0) {
                b[j + 1].chara[0] = b[j].chara[0];
                b[j + 1].chara[1] = b[j].chara[1];
                b[j + 1].chara[2] = b[j].chara[2];
                b[j + 1].initials[0] = b[j].initials[0];
                b[j + 1].initials[1] = b[j].initials[1];
                b[j + 1].initials[2] = b[j].initials[2];
                b[j + 1].initials[3] = 0;
                b[j + 1].value = b[j].value;
            }
            if (j == lo)
                break;
        }
        b[lo].chara[0] = x;
        b[lo].chara[1] = y;
        b[lo].chara[2] = z;
        b[lo].initials[0] = 32;
        b[lo].initials[1] = 32;
        b[lo].initials[2] = 32;
        b[lo].initials[3] = 0;
        b[lo].value = wb;
    }
}
