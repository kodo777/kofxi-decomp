#include "symbols.h"
extern unsigned char com_pickClassScript(Actor *a, unsigned char *p);

extern int side_getPointActor(int p);
extern int com_updateRangeZone(char *o);
extern char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3);

#define G(n) (a1 = *(unsigned short *)(o + 0xea), a2 = *(unsigned char *)(o + 0xf7), com_getCharRangeList(*(int *)(o + 0xdc), a1, a2, n))

/* com_selectScript 0x13CB60, 304 bytes */
/* desc: Chooses a new behaviour script through the data tables and stores its pointer, or null if none applies. */
void com_selectScript(char *o)
{
    unsigned short a1;
    unsigned char a2;
    int i;
    int j;
    char *p;
    char *q;
    char *r;

    if (side_getPointActor(*(int *)(o + 0xdc)) != 0) {
        i = com_getReactionScriptId(o);
        *(char *)(o + 0x25a) = i;
        if (i == 0xff) {
            *(int *)(o + 0x208) = 0;
            return;
        }
        j = com_updateRangeZone(o);
        p = G(4);
        if (p != 0) {
            i = *(unsigned char *)(p + (j + (i * 8 + 2)));
            *(short *)(o + 0x256) = i;
            p = G(3);
            if (p != 0) {
                i = com_pickClassScript((Actor *)o, (unsigned char *)p + (i * 24 + 2));
                *(short *)(o + 0x258) = i;
                p = G(5);
                if (p != 0) {
                    q = p + (i + 1) * 2;
                    r = G(5);
                    if (r != 0) {
                        *(int *)(o + 0x208) = (int)r + *(unsigned short *)q;
                    }
                }
            }
        }
    }
}
