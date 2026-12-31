#include "symbols.h"
extern void fx_drawParticleLayerCallback(void);

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int id; float v; char pad[0x108]; unsigned a; void (*fn)(void); } Ent118; /* 0x31E0F0 */

/* fx_queueParticleLayers 0x31DF90, 352 bytes */
/* desc: Adds two draw-queue entries that draw an emitter's particles for two different speed keys and depths. */
void fx_queueParticleLayers(int id, float f0, float f1)
{
    Ent118 *e;
    if (g_1da29e0 >= 399) {
        ((Unal *)0)->v = 1;
    }
    e = (Ent118 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    e->a = (unsigned)(1000.0f * f0) + 0x80000000;
    e->fn = fx_drawParticleLayerCallback;
    e->id = id;
    e->v = f0;
    e = (Ent118 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    e->a = (unsigned)(1000.0f * f1) + 0x80000000;
    e->fn = fx_drawParticleLayerCallback;
    e->id = id;
    e->v = f1;
}
