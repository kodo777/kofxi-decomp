/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9e8af0 g_9e8af0_shared_h
#define g_9e8b10 g_9e8b10_shared_h
#define file_loadDataSync file_loadDataSync_shared_h
#include "symbols.h"
#include "scene.h"
#undef g_9e8af0
#undef g_9e8b10
#undef file_loadDataSync

/* a saved input recording: length and 600 input words, 0x4B2 bytes (49 per side at 0x9CB290) */
typedef struct {
    unsigned short len;
    unsigned short data[600];
} Rec33cc90;
/* the recording being made per side (0x9E8B10, 0x4B4 bytes) */
typedef struct {
    unsigned char state;        /* 0x0 */
    unsigned char chara;        /* 0x1 */
    unsigned short len;         /* 0x2 */
    unsigned short data[600];   /* 0x4 */
} Live33cc90;
/* the recorded-input playback state per side, 12 bytes */
typedef struct {
    unsigned char state;        /* 0x0 */
    unsigned short pos;         /* 0x2 */
    Rec33cc90 *rec;             /* 0x4 the recording played back */
    Rec33cc90 *rec2;            /* 0x8 */
} Play33cc90;
extern Live33cc90 g_9e8b10[];
extern Play33cc90 g_9e8af0[];
extern Rec33cc90 g_9cb290[][49];
extern int g_1dde8b0;
extern signed char s_404e70[];
extern signed char s_404e80[];
extern unsigned char g_9e9730;
extern unsigned char g_9e9740;
void *FUN_00127120(void *, void *, unsigned int);
extern void file_loadDataSync(void *name, void *buf);

/* practice_updateCommandRecord 0x33CC90, 816 bytes */
/* desc: Practice record menu command k for the recording side: 4 removes repeated inputs, 5 clears the recording, 6 loads the saved
 * recordings and plays one, 7 saves the recording into the character's slot, 10 plays the saved one back. */
void practice_updateCommandRecord(int k)
{
    Live33cc90 *r = &g_9e8b10[g_9e9730];
    int n = g_9e9730 != 0;
    int c;
    Live33cc90 *q;
    c = g_9e8b10[n].chara = g_sides[n].member[g_sides[n].b03].m01;
    switch (k) {
    case 4:
        for (g_1dde8c8 = 0; g_1dde8c8 < r->len;) {
            q = &g_9e8b10[g_9e9730];
            if (q->data[g_1dde8c8]) {
                if (q->data[g_1dde8c8] == q->data[g_1dde8c8 + 1]) {
                    practice_deleteInputAtCursor();
                } else {
                    g_1dde8c8++;
                }
            } else {
                g_1dde8c8++;
            }
        }
        g_1dde8c8 = 0;
        break;
    case 5:
        g_9e8b10[n].len = 0;
        g_9e8b10[n].data[0] = 0;
        g_1dde8c8 = 0;
        break;
    case 6:
        g_1dde8c8 = 0;
        file_loadDataSync(s_404e70, g_1d509c0);
        {
            unsigned char *p = (unsigned char *)g_1d509c0;
            if (n) {
                p += 0xE612;
            }
            p += c * 0x4B2;
            FUN_00127120((Rec33cc90 *)((unsigned char *)g_9cb290 + n * 0xE612) + c, p, 0x4B2);
        }
        file_loadDataSync(s_404e80, g_1d509c0);
        goto load;
    case 7:
        g_9cb290[n][c].len = g_9e8b10[n].len;
        FUN_00127120(g_9cb290[n][c].data, g_9e8b10[n].data, 0x4B0);
        break;
    case 10:
    load:
        g_9e95c0 = 9;
        practice_clearInputPlayFlags();
        FUN_00127120(g_9e8b10[n].data, g_9cb290[n][c].data, 0x4B0);
        g_9e8b10[n].len = g_9cb290[n][c].len;
        g_9e8b10[n].state = 0;
        g_9e8af0[n].state = 0;
        g_9e8af0[n].pos = 0;
        g_9e8af0[n].rec = &g_9cb290[n][c];
        g_1dde8c8 = 0;
        g_1dde8b0 = 0;
        break;
    case 8:
    case 9:
        break;
    }
    g_9e9740 = 1;
}
