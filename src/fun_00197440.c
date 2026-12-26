#include "symbols.h"

/* a hit box (10 bytes) */
typedef struct {
    short x;
    short y;
    unsigned char lvl;
    unsigned char b5;
    unsigned char b6;
    unsigned char w;
    unsigned char h;
    char pad9;
} Box197440;

/* the actor as the push code reads it: Actor's position, scales and id, the boxes at 0x314 and the push amounts at 0x382 */
typedef struct {
    short posX;                 /* 0x000 = Actor.posX */
    short posY;
    char pad4[0x90 - 0x4];
    float scaleX;               /* 0x090 = Actor.scaleX */
    float scaleY;               /* 0x094 */
    char pad98[0xDC - 0x98];
    unsigned int id;            /* 0x0DC = Actor.id */
    char padE0[0x314 - 0xE0];
    Box197440 box[6 + 1];       /* 0x314; box 6 is the push box */
    char pad35a[0x382 - 0x35A];
    short push[4][3];           /* 0x382 per opposing side and member */
} Push197440;

/* a position as the push box test reads it */
typedef struct {
    short x;
    short y;
} Pos197440;

extern Pos197440 *g_9bd140;
extern Pos197440 *g_9bd0c0;
extern float g_9bd150;
extern float g_9bd158;
extern float g_9bd0d0;
extern float g_9bd0d8;
extern short g_9bd190;
extern short FUN_00197620(Push197440 *a, Push197440 *b, short d);

/* FUN_00197440 0x197440, 480 bytes */
/* desc: Push between actors a and b: when neither already pushes the other and their push boxes overlap, each gets half of the push
 * distance (opposite signs), also recorded in the side/member table g_9bcf50. */
void FUN_00197440(Push197440 *a, Push197440 *b, int i, int k)
{
    short r;
    Box197440 *ba;
    Box197440 *bb;
    short push;
    int s1;
    int m1;
    int s2;
    int m2;
    int x;
    int y;

    s1 = (a->id & 12) >> 2;
    m1 = (a->id & 48) >> 4;
    s2 = (b->id & 12) >> 2;
    m2 = (b->id & 48) >> 4;
    g_9bd140 = (Pos197440 *)&a->posX;
    ba = &a->box[6];
    g_9bd158 = a->scaleX;
    g_9bd150 = a->scaleY;
    g_9bd0c0 = (Pos197440 *)&b->posX;
    bb = &b->box[6];
    g_9bd0d8 = b->scaleX;
    g_9bd0d0 = b->scaleY;
    if (a->push[s2][m2]) {
        return;
    }
    if (b->push[s1][m1]) {
        return;
    }
    r = actor_testBoxOverlap((short *)ba, (short *)bb, 0);
    if (r == -1) {
        return;
    }
    push = FUN_00197620(a, b, math_fabsf(g_9bd190));
    a->push[s2][m2] = push / 2;
    b->push[s1][m1] = -(push / 2);
    x = s1 * 4 + m1;
    y = s2 * 4 + m2;
    g_9bcf50[x][y] = push / 2;
    g_9bcf50[y][x] = -(push / 2);
}
