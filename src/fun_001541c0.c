#include "symbols.h"

typedef struct {
    float x, y, spd, scale;
    unsigned char kind;
    char pad[3];
} Part;
typedef struct {
    Part parts[100];
    int  a;
    int  b;
} Emitter;

extern float rand_gameUnitFloat(void);

/* desc: Gives the 100 weather particles random positions, depths, fall speeds and kinds. */
void stage_WeatherParticleInit(Emitter *e)
{
    int i;
    Part *p = e->parts;
    e->a = 0;
    e->b = 180;
    for (i = 0; i < 100; i++) {
        p->y = rand_gameUnitFloat() * 704.0f;
        p->x = rand_gameUnitFloat() * 1536.0f;
        if (((int)(rand_gameUnitFloat() * 5.0f) & 1) != 0) p->spd = 2.6f;
        else p->spd = 11.8f;
        p->scale = rand_gameUnitFloat() * 2.0f + 0.5f;
        p->kind = (unsigned char)(rand_gameUnitFloat() * 3.0f);
        p++;
    }
}
