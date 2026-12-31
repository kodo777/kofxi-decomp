#include "symbols.h"
void FUN_00311c00(int, int, int, int, int);
void pause_flushCommandListPacket(void);

/* pause_renderCommandListPage 0x311F50, 432 bytes */
/* desc: Lays out and draws the glyph codes of one character's command list page. */
void pause_renderCommandListPage(int a, int b)
{
    int x = 12;
    int y = 16;
    unsigned short *p;
    int c;

    FUN_0010cee0(0);
    p = (unsigned short *)((char *)g_1d50990 + g_1d50990[(b & 0xff) + (a & 0xff) * g_1d4d920]);
    g_1d4d948 = 0;
    pause_uploadCommandListFont();
    pause_resetCommandListPacket();
    while ((c = *p) != 0xffff) {
        if (c == 0xfffe) {
            x = 12;
            y += 24;
        } else if (c == 0xfffd) {
            x += 24;
        } else {
            int v = c & 0xffff;
            FUN_00311c00(x, y, (unsigned short)(v / 100),
                         (unsigned short)((v % 10) * 24),
                         (unsigned short)((v % 100 / 10) * 24));
            g_1d4d948++;
            if (g_1d4d948 == 64) {
                pause_flushCommandListPacket();
                g_1d4d948 = 0;
            }
            x += 24;
        }
        p++;
    }
    pause_flushCommandListPacket();
}
