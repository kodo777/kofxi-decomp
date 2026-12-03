#include "symbols.h"

#define BODY(A, B)                       \
    if (*(unsigned char *)p == 0) {                   \
        director_killCtrlTask(5, 0);              \
        director_killCtrlTask(6, 0);              \
        director_killCtrlTask(7, 0);              \
        director_killCtrlTask(8, 0);              \
        director_killCtrlTask(9, 0);              \
        director_createCtrlTask(A, 1, 0);           \
    } else {                             \
        director_killCtrlTask(34, 0);             \
        director_killCtrlTask(35, 0);             \
        director_killCtrlTask(36, 0);             \
        director_killCtrlTask(37, 0);             \
        director_killCtrlTask(38, 0);             \
        director_createCtrlTask(B, 1, 0);           \
    }                                    \
    p[1]++;                              \
    break;

/* scene_LeaderSelectSideCtrlTask 0x137BA0, 1056 bytes */
/* desc: Per-side leader select task that creates and kills director controls according to its state byte. */
void scene_LeaderSelectSideCtrlTask(int *arg)
{
    char *p = (char *)arg[4];

    switch (p[1]) {
    case 0x00: BODY(5, 34)
    case 0x01: break;
    case 0x10: BODY(6, 35)
    case 0x11: break;
    case 0x20: BODY(7, 36)
    case 0x21: break;
    case 0x30: BODY(8, 37)
    case 0x31: break;
    case 0x40: BODY(9, 38)
    case 0x41: break;
    }
}
