#include "symbols.h"

extern void bullet_createFromCommand(unsigned short a, unsigned short b, unsigned short c, short d, short e, unsigned short f, void *g);

typedef struct { unsigned short v[6]; } P;
typedef struct { char pad[0x90]; float x, y; } Q;

/* bullet_cmdCreateBullet 0x143AA0, 224 bytes */
/* desc: Script command that creates a bullet at a scaled offset when the object's flag 2 is set. */
int bullet_cmdCreateBullet(P *a, Q *b)
{
    if (*((unsigned char *)b + 0x438) & 2) {
        bullet_createFromCommand(a->v[0], a->v[1], a->v[2],
                     (float)(unsigned int)a->v[3] * b->x,
                     (float)(unsigned int)a->v[4] * b->y,
                     a->v[5], b);
    }
    return 6;
}
