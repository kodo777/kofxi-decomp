#include "symbols.h"

typedef struct {
    char pad0[0x8c];
    unsigned char b8c;
    float f90;
    float f94;
    char pad98[0x52];
    unsigned short h_ea;
    char pad_ec[0x2b2];
    unsigned char b39e;
    unsigned char b39f;
} Obj97b;

extern void *g_9bd0c0;
extern float g_9bd0d0;
extern float g_9bd0d8;
extern unsigned short g_9bd0e0;
extern unsigned char g_9bd0e8;
extern int g_9bd0f0;
extern Obj97b *g_9bd0f8;
extern void *g_9bd180;

/* actor_setupCheckDefender 0x197190, 160 bytes */
/* desc: loads the queued defender's box check globals and returns -1 if it should not be checked */
int actor_setupCheckDefender(void)
{
    if (g_9bd0f0 & 0x608f00) {
        g_9bd180 = g_9bd0f8;
        g_9bd0c0 = g_9bd0f8;
        g_9bd0c8 = (void *)((char *)g_9bd0f8 + 0x314);
        g_9bd0e8 = g_9bd0f8->b8c;
        g_9bd0d8 = g_9bd0f8->f90;
        g_9bd0d0 = g_9bd0f8->f94;
        g_9bd0e0 = g_9bd0f8->h_ea;
        return -(short)!((unsigned char)(g_9bd0f8->b39f & g_9bd0f8->b39e) & 0xf);
    }
    return -1;
}
