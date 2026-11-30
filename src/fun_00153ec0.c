#include "symbols.h"
#include "camera.h"

typedef struct {
    float x, y, spd, vy, pad;
} Part;
typedef struct {
    Part parts[100];
    float dx;
    int t;
} Emitter;

extern float rand_gameUnitFloat(void);
extern void fx_queueParticleLayers(Emitter *e, float a, float b);

/* desc: Moves 100 falling particles with a randomly changing sideways drift, respawns those that leave the area and queues them
 * for drawing. */
void stage_WeatherParticleTask(void *arg)
{
    int i;
    Emitter *e = *(Emitter **)((char *)arg + 0x10);
    Part *p;
    if (g_92f348 & 2) return;
    if (e->t-- == 0) {
        e->dx = -10.0f * rand_gameUnitFloat();
        e->t = 60.0f * (5.0f * rand_gameUnitFloat());
    }
    i = 0;
    p = e->parts;
    for (; i < 100; i++, p++) {
        if (g_92f348 & 0x20) continue;
        p->y += p->vy;
        p->x += e->dx;
        if (i >= 70) {
            if (!(p->y < 704.0f) || p->x < 0.0f) {
                p->y = 480.0f * rand_gameUnitFloat() + (float)g_cam.viewTop;
                p->x = 160.0f * rand_gameUnitFloat() + (float)g_cam.viewRight;
                if (((int)(5.0f * rand_gameUnitFloat()) & 1) != 0) p->spd = 2.6f;
                else p->spd = 11.8f;
            }
        } else {
            if (!(p->y < 704.0f) || p->x < 0.0f || !(p->x <= 1536.0f)) {
                p->y = (float)g_cam.viewTop;
                p->x = 1536.0f * rand_gameUnitFloat();
                if (((int)(5.0f * rand_gameUnitFloat()) & 1) != 0) p->spd = 2.6f;
                else p->spd = 11.8f;
            }
        }
    }
    fx_queueParticleLayers(e, 2.6f, 11.8f);
}
