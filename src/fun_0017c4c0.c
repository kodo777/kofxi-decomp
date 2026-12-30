/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_92ee90 g_92ee90_shared_h
#define g_92ecd0 g_92ecd0_shared_h
#define g_9bda70 g_9bda70_shared_h
#define FUN_0017c4c0 FUN_0017c4c0_shared_h
#define scene_NameEntryCheckBannedName scene_NameEntryCheckBannedName_shared_h
#define g_92edf0 g_92edf0_shared_h
#define g_92ed50 g_92ed50_shared_h
#define g_92ec50 g_92ec50_shared_h
#define g_92edf0 g_92edf0_shared_h
#define g_92ed50 g_92ed50_shared_h
#define g_92ec50 g_92ec50_shared_h
#include "symbols.h"
#undef g_92ee90
#undef g_92ecd0
#undef g_9bda70
#undef FUN_0017c4c0
#undef scene_NameEntryCheckBannedName
#undef g_92edf0
#undef g_92ed50
#undef g_92ec50
#undef g_92edf0
#undef g_92ed50
#undef g_92ec50

/* a records row with a 4-byte score, 16 bytes: three character ids, initials, score */
typedef struct {
    short chara[3];
    char initials[4];
    unsigned int score;
} Row16_17c4c0;
/* a records row with a win count, 12 bytes */
typedef struct {
    short chara[3];
    char initials[4];
    unsigned short wins;
} Row12_17c4c0;
typedef struct {
    unsigned char b00;
    char unk1;
    char name[4];
    char unk6[20];
    short h1a;
    short h1c;
    short h1e;
    short h20;
    short h22;
    short h24;
    char unk38[6];
} Entry17c4c0;
typedef struct {
    int i00;
    int i04;
    char unk8[28];
    Entry17c4c0 n;
} Naming17c4c0;
typedef struct {
    short u;
    short v;
    short w;
    short h;
} Cell17c4c0;
extern Row16_17c4c0 g_92ee90[10];
extern Row12_17c4c0 g_92ecd0[10];
extern unsigned int g_9bda70;
void FUN_0017c4c0(unsigned char side);
char scene_NameEntryCheckBannedName(char *name);
void scene_NameEntryUpdateRepeatKeys(void);
extern Naming17c4c0 g_9bb6d0[4];
extern unsigned short g_9bb6b0[4];
extern Row16_17c4c0 g_92edf0[10];
extern Row16_17c4c0 g_92ed50[10];
extern Row12_17c4c0 g_92ec50[10];
extern short g_363888[4];
extern short g_363890[4];
extern char g_3638f0[64];
extern Cell17c4c0 g_363930[63];
extern Cell17c4c0 s_366210[];
extern Cell17c4c0 s_366138[];
extern short g_9bb810[4];
void FUN_0014e3f0(int id, int n);

/* FUN_0017c4c0 0x17C4C0, 2864 bytes */
/* desc: Name entry of one side for the records: moves the cursor over the letter grid, enters or deletes initials (banned names
 * refused), draws the entry and on confirmation writes the initials into the side's records row. The unit is padded to 32768 bytes
 * (config/size_large.txt): it matches only in a source of more than 32760 bytes. */
void FUN_0017c4c0(unsigned char side)
{
    Naming17c4c0 *w;
    Entry17c4c0 *n;
    unsigned short keys;
    char name[4];
    char bad;
    unsigned char k;
    unsigned char i;
    short y;

    w = &g_9bb6d0[side];
    n = &w->n;
    if (w->i04 & 2) {
        n->b00 = 32;
        w->i04 &= ~2;
    }
    scene_NameEntryUpdateRepeatKeys();
    switch (n->b00) {
    case 0:
        scene_NameEntryInsertRecord(side);
        n->b00 = 16;
    case 16:
        n->h22 = side * 320 + 114;
        n->h24 = -4;
        n->name[0] = 0;
        n->name[1] = 60;
        n->name[2] = 60;
        n->name[3] = 60;
        n->h1a = 0;
        n->h1c = 0;
        n->h1e = 30;
        w->i04 = 0;
        g_9bb810[side] = 1200;
        n->b00 = 17;
        break;
    case 17:
        keys = g_9bb6b0[side];
        if (keys & 2) {
            FUN_0014e3f0(0x125, 0);
            n->h1c++;
            if (n->h1c > 62) {
                if (n->h1a <= 2) {
                    n->h1c = 0;
                } else {
                    n->h1c = 61;
                }
            }
        }
        if (keys & 1) {
            FUN_0014e3f0(0x125, 0);
            n->h1c--;
            k = 61;
            if (n->h1a <= 2) {
                k = 0;
            }
            if (n->h1c < k) {
                n->h1c = 62;
            }
        }
        if (keys & 7936) {
            switch (n->h1c) {
            case 61:
                FUN_0014e3f0(0x13E, 0);
                n->name[n->h1a] = 60;
                n->h1a--;
                if (n->h1a < 0) {
                    n->h1a = 0;
                }
                break;
            case 62:
                FUN_0014e3f0(0x126, 0);
                n->h1c = 60;
                n->b00 = 32;
                break;
            default:
                FUN_0014e3f0(0x126, 0);
                n->h1a++;
                if (n->h1a >= 3) {
                    n->h1c = 62;
                }
                break;
            }
        }
        break;
    case 32:
        for (i = n->h1a; i < 4; i++) {
            n->name[i] = 60;
        }
        for (i = 0; i < 4; i++) {
            if (n->name[i] == 61 || n->name[i] == 62) {
                n->name[i] = 60;
            }
        }
        name[0] = g_3638f0[n->name[0]];
        name[1] = g_3638f0[n->name[1]];
        name[2] = g_3638f0[n->name[2]];
        name[3] = 0;
        bad = scene_NameEntryCheckBannedName(name);
        switch (bad) {
        case 0:
        case 1:
            n->name[0] = 10;
            n->name[1] = 14;
            n->name[2] = 5;
            break;
        case 2:
            break;
        }
        n->b00 = 33;
    case 33:
        if (g_9bda58[side] & 1) {
            if (g_gameMode == 4) {
                g_92edf0[g_9bb828[side]].initials[0] = g_3638f0[n->name[0]];
                g_92edf0[g_9bb828[side]].initials[1] = g_3638f0[n->name[1]];
                g_92edf0[g_9bb828[side]].initials[2] = g_3638f0[n->name[2]];
                g_92edf0[g_9bb828[side]].initials[3] = 0;
            } else if (g_gameMode == 2) {
                g_92ed50[g_9bb828[side]].initials[0] = g_3638f0[n->name[0]];
                g_92ed50[g_9bb828[side]].initials[1] = g_3638f0[n->name[1]];
                g_92ed50[g_9bb828[side]].initials[2] = g_3638f0[n->name[2]];
                g_92ed50[g_9bb828[side]].initials[3] = 0;
            } else {
                g_92ee90[g_9bb828[side]].initials[0] = g_3638f0[n->name[0]];
                g_92ee90[g_9bb828[side]].initials[1] = g_3638f0[n->name[1]];
                g_92ee90[g_9bb828[side]].initials[2] = g_3638f0[n->name[2]];
                g_92ee90[g_9bb828[side]].initials[3] = 0;
            }
        }
        if (g_9bda58[side] & 2) {
            if (g_gameMode == 6) {
                g_92ec50[g_9bb820[side]].initials[0] = g_3638f0[n->name[0]];
                g_92ec50[g_9bb820[side]].initials[1] = g_3638f0[n->name[1]];
                g_92ec50[g_9bb820[side]].initials[2] = g_3638f0[n->name[2]];
                g_92ec50[g_9bb820[side]].initials[3] = 0;
            } else {
                g_92ecd0[g_9bb820[side]].initials[0] = g_3638f0[n->name[0]];
                g_92ecd0[g_9bb820[side]].initials[1] = g_3638f0[n->name[1]];
                g_92ecd0[g_9bb820[side]].initials[2] = g_3638f0[n->name[2]];
                g_92ecd0[g_9bb820[side]].initials[3] = 0;
            }
        }
        w->i04 |= 8;
        w->i04 |= 4;
        n->h20 = 180;
        n->b00 = 48;
        break;
    case 48:
        n->h20--;
        if (n->h20 < 0) {
            g_9bda58[side] &= 254;
            g_9bda58[side] |= 4;
            g_9bda58[side] &= 253;
            g_9bda58[side] |= 8;
            n->b00 = 32;
            return;
        }
    }
    if (!(w->i04 & 8)) {
        n->name[n->h1a] = n->h1c;
    }
    y = g_363890[side];
    y += (short)(g_9cb280 ? 8 : 20);
    if (g_sceneId == 780) {
        y += 16;
    }
    gfx_drawString((char *)s_366210, g_9bd538, (float)g_363888[side], (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    gfx_drawString((char *)s_366138, g_9bd538, (float)(g_363888[side] + 80), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    for (k = 0; k < 4; k++) {
        if (k == n->h1a) {
            if (w->i04 & 1) {
                y = g_363890[side] + 6;
                y += (short)(g_9cb280 ? 8 : 20);
                if (g_sceneId == 780) {
                    y += 16;
                }
                gfx_drawString((char *)&g_363930[n->name[k]], g_9bd538, (float)(g_363888[side] + 96 + (k * 16)), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
            continue;
        }
        y = g_363890[side] + 6;
        y += (short)(g_9cb280 ? 8 : 20);
        if (g_sceneId == 780) {
            y += 16;
        }
        gfx_drawString((char *)&g_363930[n->name[k]], g_9bd538, (float)(g_363888[side] + 96 + (k * 16)), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (!(w->i04 & 4)) {
        g_9bb810[side]--;
        if (g_9bb810[side] < 0) {
            w->i04 |= 2;
            w->i04 |= 4;
        }
        if (g_9bda70 % 5 == 0) {
            w->i04 ^= 1;
        }
    } else {
        w->i04 |= 1;
    }
}
