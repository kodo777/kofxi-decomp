#include "symbols.h"
extern void director_registerSprite(int a, int b, void *t, int c);


extern char s_403ef0[];
extern void director_spriteTask(void);
extern float director_getSlotDepth(int a, int b);
extern void director_initSpriteState(int a, int b, void *p, int c);

/* director_createSpriteTask 0x3239E0, 240 bytes */
/* desc: Creates a "Director Sprite" task and registers it in its sprite slot. */
void director_createSpriteTask(int a0, int a1, int a2, int a3, int a4, int a5)
{
    Task *t = task_create(director_spriteTask, s_403ef0, 64, 316, 0);
    if (t != 0) {
        char *d = t->work;
        *(float *)(d + 16) = director_getSlotDepth(a0, a2);
        director_initSpriteState(a0, a1, d + 200, a5);
        *(short *)(d + 224) = a3;
        *(short *)(d + 226) = a4;
        *(short *)(d + 222) = a2;
        *(short *)(d + 220) = a5;
        director_registerSprite(a0, a2, t, a5);
    }
}
