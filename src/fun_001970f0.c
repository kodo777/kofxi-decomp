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
} Obj97;

extern void *g_9bd140;
extern void *g_9bd148;
extern float g_9bd150;
extern float g_9bd158;
extern unsigned short g_9bd160;
extern unsigned char g_9bd168;
extern int g_9bd170;
extern Obj97 *g_9bd178;
extern void *g_9bd188;

/* actor_setupCheckAttacker 0x1970F0, 160 bytes */
/* desc: loads the queued attacker's box check globals and returns -1 if it should not be checked */
int actor_setupCheckAttacker(void)
{
    if (g_9bd170 & 0x708f00) {
        g_9bd188 = g_9bd178;
        g_9bd140 = g_9bd178;
        g_9bd148 = (char *)g_9bd178 + 0x314;
        g_9bd168 = g_9bd178->b8c;
        g_9bd158 = g_9bd178->f90;
        g_9bd150 = g_9bd178->f94;
        g_9bd160 = g_9bd178->h_ea;
        return -(short)!((unsigned char)(g_9bd178->b39f & g_9bd178->b39e) & 0xf);
    }
    return -1;
}
