#include "symbols.h"

extern unsigned char g_1dcf360;
extern unsigned char g_9e9700[];
extern int g_9e9708[];
extern int g_9bd430[];
extern void file_createLoadFileToBufferTask(char *a0, int *out, int *a2);
extern void file_buildCharaUniPath(char *a, int n);

#define ODD(src) \
        if (file_countFreeCharaCacheSlots() == 0) { \
            g_1dcf360 = 0xFF; \
            break; \
        } \
        s0 = src; \
        if (s0 == 0xFF) { \
            g_1dcf360 = g_1dcf360 + 2; \
            break; \
        } \
        if (file_findCachedCharaData(s0)) { \
            g_1dcf360 = g_1dcf360 + 2; \
            break; \
        } \
        if (file_getLoadStatus(0, 0) == -1) { \
            file_buildCharaUniPath(buf, s0); \
            i = file_findFreeCharaCacheSlot(); \
            p = &g_9e9708[i]; \
            *p = heap_allocFromTop64(0x183800); \
            g_9e9700[i] = s0; \
            file_createLoadFileToBufferTask(buf, g_9bd430, p); \
            g_1dcf360 = g_1dcf360 + 1; \
        } \
        break;

#define EVEN \
        r = file_getLoadStatus(0, 0); \
        if (r == -2) break; \
        file_resetLoadStatus(); \
        g_1dcf360 = g_1dcf360 + 1;

/* scene_LeaderSelectCharaLoadTask 0x32D410, 2160 bytes */
/* desc: task created by the leader select director that loads a per-character file for each selected member into a three-entry
 * cache */
void scene_LeaderSelectCharaLoadTask(void)
{
    char buf[256];
    unsigned char s0;
    int i;
    int *p;
    signed char r;

    switch (g_1dcf360) {
    case 0:
        if (g_415d28 != 0) break;
        g_1dcf360 = g_1dcf360 + 1;
    case 1:
        ODD(g_sides[1].member[2].charaId)
    case 2:
        EVEN
    case 3:
        ODD(g_sides[1].member[1].charaId)
    case 4:
        EVEN
    case 5:
        ODD(g_sides[1].member[0].charaId)
    case 6:
        EVEN
    case 7:
        ODD(g_sides[0].member[2].charaId)
    case 8:
        EVEN
    case 9:
        ODD(g_sides[0].member[1].charaId)
    case 10:
        EVEN
    case 11:
        ODD(g_sides[0].member[0].charaId)
    case 12:
        r = file_getLoadStatus(0, 0);
        if (r == -2) break;
        file_resetLoadStatus();
    case 13:
        g_1dcf360 = 0xFF;
        break;
    case 0xFF:
        break;
    }
}
