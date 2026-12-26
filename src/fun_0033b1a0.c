/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9e8b10 g_9e8b10_shared_h
#define g_9e8af0 g_9e8af0_shared_h
#include "symbols.h"
#include "scene.h"
#include "practice.h"
#undef g_9e8b10
#undef g_9e8af0

/* a saved input recording: length and 1200 bytes of input, 0x4B2 bytes (49 per side at 0x9CB290) */
typedef struct {
    unsigned short len;
    unsigned char data[1200];
} Rec33b1a0;
/* the recording being made per side (0x9E8B10, 0x4B4 bytes) */
typedef struct {
    unsigned char state;        /* 0x0 1 = recording */
    unsigned char chara;        /* 0x1 */
    unsigned short len;         /* 0x2 */
    unsigned char data[1200];   /* 0x4 */
} Live33b1a0;
/* the recorded-input playback state per side, 12 bytes */
typedef struct {
    unsigned char state;        /* 0x0 */
    unsigned short pos;         /* 0x2 */
    Rec33b1a0 *rec;             /* 0x4 the recording played back */
    int i08;
} Play33b1a0;
extern Rec33b1a0 g_9cb290[][49];
extern Play33b1a0 g_9e8af0[];
extern Live33b1a0 g_9e8b10[];
extern char s_404b90[];
extern int g_9bda48;
extern int g_1dde8b0;
extern int g_1dde8b8;
extern unsigned char g_1dde878;
extern unsigned char g_1dde888;
void practice_handleSelectButton(int);
void *FUN_00127120(void *, void *, unsigned int);

/* practice_handleSelectButton 0x33B1A0, 832 bytes */
/* desc: Select button of side n in practice: in the record/playback mode (g_9e95c0 == 9) it starts recording or, after one, saves it
 * into the side's slot for the active character and starts playback; otherwise by the select option: none, the practice menu, or pause. */
void practice_handleSelectButton(int n)
{
    unsigned char c;
    Rec33b1a0 *r;
    int o = !n;
    if (g_9e95c0 == 9) {
        switch (g_1dde8b8) {
        case 0:
            if (g_9e9738) {
                return;
            }
            if (g_9e8b10[o].state == 0) {
                g_9e8b10[n].state = 1;
                g_9e8b10[n].len = 0;
                o = g_sides[n].b03;
                g_9e8b10[n].chara = g_sides[n].member[o].m01;
            }
            g_1dde818 = 0;
            return;
        case 3:
            if (g_9bd590 == 0) {
                practice_clearInputPlayFlags();
                o = g_sides[n].b03;
                g_9e8b10[n].chara = (c = g_sides[n].member[o].m01);
                r = &g_9cb290[n][c];
                FUN_00127120(g_9e8b10[n].data, r->data, 1200);
                g_9e8b10[n].len = r->len;
                g_9e8b10[n].state = 0;
                g_9e8af0[n].state = 0;
                g_9e8af0[n].pos = 0;
                g_9e8af0[n].rec = r;
                g_9e95c0 = 9;
                g_1dde8c8 = 0;
                g_1dde8b0 = 0;
                g_1dde878 = c;
                pause_open();
            } else {
                g_1dde818 = 0;
                g_1dde8f0 = 0;
                g_1dde888 = 0;
            }
            break;
        }
        return;
    }
    switch (g_practice.oA) {
    case 0:
        return;
    case 1:
        if (!g_9e9738) {
            g_9bda48 = 0;
            g_1dde7e8 = 0;
            task_create(menu_closeBarsTask, s_404b90, 0, 0, 0);
            g_1dde818 = 8;
            g_1dde810 = 0;
            g_9e9738 = 1;
            FUN_001272d8(&g_1dde868, 0xFF, 11);
        }
        break;
    case 2:
        g_9e95c0 = (n) ? (2) : (1);
        pause_open();
        break;
    }
}
