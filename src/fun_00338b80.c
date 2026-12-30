#include "symbols.h"
extern void practice_drawCenteredText(int, int, void *);
#include "practice.h"

typedef struct { int pad[4]; char *p; } S338b80;

extern void menu_updateItemExit(S338b80 *);
extern int *side_getPointActorByIndex(int);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartSizedZAlpha(void *, int, int, int, int, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, int);

extern unsigned short g_3d2640[][6];
extern int g_3d2790[];
extern unsigned short g_3d270c[], g_3d2718[], g_3d2724[], g_3d2784[];
extern char g_3d28b0[][20], g_3d28f0[][20], g_3d29e0[][20], g_3d2a80[][20];
extern char g_3d2ab0[][20], g_3d2b50[][20], g_3d2b80[][20], g_3d2bd0[][20];
extern char g_3d2c40[][20], g_3d2dd0[][20], g_3d2e50[];

/* practice_settingsItemTask 0x338B80, 1888 bytes */
/* desc: Item task of the practice settings page that animates and draws one label or option value. */
void practice_settingsItemTask(S338b80 *a)
{
    char *p;
    int x, y;

    menu_updateItemExit(a);
    p = a->p;
    x = *(short *)(p + 2);
    y = *(short *)(p + 4);
    switch (p[0]) {
    case 0:
        gfx_drawUiPartSizedZAlpha(g_3d270c, x, y, -22492, 32, 32, 160);
        gfx_drawUiPartSizedZAlpha(g_3d2718, x + 32, y, -22492, 128, 32, 160);
        gfx_drawUiPartSizedZAlpha(g_3d2724, x + 160, y, -22492, 32, 32, 160);
        gfx_drawUiPart(g_3d2640[g_3d2790[p[0]]], x, y);
        break;
    case 1: case 3: case 5: case 7: case 9: case 11: case 13: case 15:
    case 17: case 19: case 22: case 23:
        gfx_drawUiPart(g_3d2640[g_3d2790[p[0]]], x, y);
        break;
    case 21: {
        int *s = side_getPointActorByIndex(0);
        int *o = side_getPointActorByIndex(1);
        if ((s[0x48c / 4] & 0x6000) || (o[0x48c / 4] & 0x6000)
            || (s[0x494 / 4] & 0x10000) || (o[0x494 / 4] & 0x10000)) {
            gfx_drawUiPartAlpha(g_3d2640[g_3d2790[p[0]]], x, y, 128);
        } else {
            gfx_drawUiPart(g_3d2640[g_3d2790[p[0]]], x, y);
        }
        break;
    }
    case 24:
        gfx_drawUiPartSizedZAlpha(g_3d270c, x, y, -22492, 32, 32, 160);
        gfx_drawUiPartSizedZAlpha(g_3d2718, x + 32, y, -22492, 128, 32, 160);
        gfx_drawUiPartSizedZAlpha(g_3d2724, x + 160, y, -22492, 32, 32, 160);
        gfx_drawUiPart(g_3d2640[g_3d2790[p[0]]], x, y);
        break;
    case 25:
        gfx_drawUiPartRotated(g_3d2784, x, y, -22477, 90);
        break;
    case 2:
        if (g_practice.o0 == 1) {
            pad_isAnyPortDisconnected();
            practice_drawCenteredText(x, y, g_3d28b0[g_practice.o0]);
        } else {
            practice_drawCenteredText(x, y, g_3d28b0[g_practice.o0]);
        }
        break;
    case 4:
        if (g_practice.o0 == 1 || g_practice.o0 == 2) {
            practice_drawCenteredText(x, y, g_3d2e50);
        } else {
            practice_drawCenteredText(x, y, g_3d28f0[g_practice.o1]);
        }
        break;
    case 6:
        if (g_practice.o0 == 1 || g_practice.o0 == 2 || g_practice.o1 == 11) {
            practice_drawCenteredText(x, y, g_3d2e50);
        } else {
            practice_drawCenteredText(x, y, g_3d29e0[g_practice.o2]);
        }
        break;
    case 8:
        if (g_practice.o0 != 2 && (g_practice.o0 != 0 || g_practice.o1 != 11)) {
            practice_drawCenteredText(x, y, g_3d2a80[g_practice.o3]);
        } else {
            practice_drawCenteredText(x, y, g_3d2e50);
        }
        break;
    case 10:
        switch (g_practice.o0) {
        case 1:
        case 2:
            practice_drawCenteredText(x, y, g_3d2e50);
            break;
        case 0:
            switch (g_practice.o1) {
            case 7: case 8: case 10: case 11:
                practice_drawCenteredText(x, y, g_3d2e50);
                break;
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 9:
                practice_drawCenteredText(x, y, g_3d2ab0[g_practice.o4]);
                break;
            }
            break;
        }
        break;
    case 12:
        practice_drawCenteredText(x, y, g_3d2b50[g_practice.o5]);
        break;
    case 14:
        practice_drawCenteredText(x, y, g_3d2b80[g_practice.o6]);
        break;
    case 16:
        if (g_practice.o5 != 1) {
            practice_drawCenteredText(x, y, g_3d2e50);
        } else {
            practice_drawCenteredText(x, y, g_3d2bd0[g_practice.o8]);
        }
        break;
    case 18:
        practice_drawCenteredText(x, y, g_3d2c40[g_practice.o9]);
        break;
    case 20:
        if (g_practice.o0 == 2) {
            practice_drawCenteredText(x, y, g_3d2e50);
        } else if (g_practice.o1 != 0 && g_practice.oA == 0) {
            practice_drawCenteredText(x, y, g_3d2e50);
        } else {
            practice_drawCenteredText(x, y, g_3d2dd0[g_practice.oA]);
        }
        break;
    }
}
