#include "symbols.h"

extern char *side_getPointActor(int p);

/* actor_checkCmdPointMode 0x167BB0, 144 bytes */
/* desc: Command check that the point actor's 0x2000 mode flag agrees with the entry's mode byte. */
int actor_checkCmdPointMode(char *a, char *b)
{
    int r = 0;
    char *p = side_getPointActor(*(int *)(a + 220));
    switch (*(unsigned char *)(b + 38)) {
    case 0:
        if (!(*(int *)(p + 1168) & 0x2000)) r = 1;
        break;
    case 1:
        if (*(int *)(p + 1168) & 0x2000) r = 1;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}
