/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define menu_queueMessageTile menu_queueMessageTile_shared_h
#include "symbols.h"
#undef menu_queueMessageTile

/* a message image's entry: palette, rows, columns, first tile */
typedef struct {
    unsigned short palette;
    unsigned short rows;
    unsigned short cols;
    unsigned short tile;
} Img3013a0;

/* a message's screen position */
typedef struct {
    short x;
    short y;
} Pos3013a0;

extern int g_1cb0c30;
extern Pos3013a0 g_3c06c0[];
extern void FUN_00101150(int, int);
extern void FUN_001017f0(void *, void *);
extern void FUN_0020c110(void *);
/* the tile index passed as a 64-bit value: the original sets up the arguments in this order only so */
extern void menu_queueMessageTile(int x, int y, unsigned long tile);

/* menu_drawMessageImage 0x3013A0, 528 bytes */
/* desc: Uploads one message image's palette and 32x32 tiles and draws them at the image's position in batches of ten. */
void menu_drawMessageImage(int n)
{
    char im[0x60];
    short x = g_3c06c0[n].x;
    short y = g_3c06c0[n].y;
    Img3013a0 *h = (Img3013a0 *)menu_getMessageImageEntry(n);
    unsigned short w;
    unsigned short i;
    unsigned short j;
    unsigned short k;
    unsigned short a;

    a = h->palette;
    g_1cb0c30 = 0;
    FUN_0020c110(g_9eb7d8 + ((a * 0x400) + 0x1000));
    a = h->rows;
    w = h->cols;
    k = h->tile;
    FUN_0020c0f0();
    for (i = 0; i < a; i++) {
        for (j = 0; j < w; j++) {
            FUN_00101150(0, 0);
            FUN_001014c8(im, (g_1cb0c30 * 8) + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
            FUN_0010cee0(0);
            FUN_001017f0(im, g_9eb7d8 + ((k * 0x400) + 0x7000));
            FUN_00101150(0, 0);
            menu_queueMessageTile(x + (i * 32), y + (j * 32), g_1cb0c30);
            if ((++g_1cb0c30) == 10) {
                menu_flushMessageTiles();
                g_1cb0c30 = 0;
            }
            k++;
        }
    }
    if (g_1cb0c30) {
        menu_flushMessageTiles();
        g_1cb0c30 = 0;
    }
}
