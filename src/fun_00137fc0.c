#include "symbols.h"

typedef struct { float a, b, c; } Row;
typedef struct { Row r[2]; } T6;

/* scene_LeaderSelectChoiceCtrlTask 0x137FC0, 304 bytes */
/* desc: Per-side leader select task that creates one director control from a table according to the requested state. */
void scene_LeaderSelectChoiceCtrlTask(int *arg0)
{
    T6 v = *(T6 *)g_35dba0;
    unsigned char *p = (unsigned char *)arg0[4];
    int idx = p[0] & 1;
    int s = ((signed char *)p)[1];

    switch (s) {
    case 0:
        break;
    case 0x10:
        director_createCtrlTask(*(int *)&v.r[idx].a, 1, 0);
        p[1] = 0x40;
        break;
    case 0x20:
        director_createCtrlTask(*(int *)&v.r[idx].b, 1, 0);
        p[1] = 0x40;
        break;
    case 0x30:
        director_createCtrlTask(*(int *)&v.r[idx].c, 1, 0);
        p[1] = 0x40;
        break;
    case 0x40:
        break;
    }
}
