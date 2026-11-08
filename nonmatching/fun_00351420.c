/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"
#include "scene.h"

extern void FUN_00350dc0(void);
extern int FUN_002ed2f0(unsigned char *p, int n, unsigned char *a, unsigned char *b);

/* FUN_00351420 0x351420, 240 bytes */
int FUN_00351420(void)
{
    unsigned char buf[4];
    unsigned char t[4];
    unsigned char c;
    Side *s;

    FUN_00350dc0();
    if (FUN_002ed2f0(buf, 4, t, &c) != 0 && c != g_9e9490) {
        s = &g_sides[g_9e9488];
        s->b28 = buf[0];
        s->b29 = buf[1];
        s->b2a = buf[2];
        s->member[buf[0]].m10 = 0;
        s->member[buf[1]].m10 = 1;
        s->member[buf[2]].m10 = 2;
        return 1;
    }
    return 0;
}
