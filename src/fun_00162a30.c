#include "symbols.h"

typedef struct Obj {
    char pad0[4];
    float f4;
    char pad8[0xDC - 8];
    int fDC;
    char pad_e0[0x266 - 0xE0];
    unsigned short h266;
    char pad268[0x2AE - 0x268];
    char b2AE;
    char pad2AF[0x2D6 - 0x2AF];
    char b2D6;
    char pad2D7[0x2FE - 0x2D7];
    char b2FE;
} Obj;
typedef struct Info { char pad[12]; unsigned short h0C; unsigned char b0E; unsigned char b0F; unsigned char b10; } Info;
typedef struct Sub { char pad[0x270]; unsigned int f270; } Sub;
extern Info *task_getParentWork(void *p);
extern Sub *side_getMemberActor(int a);
extern void actor_addToDrawQueue(Obj *o);
extern void actor_queueCollision(Obj *o);

/* desc: AFT ghost task like aft_ghostTask but drawing only when bit 1 of the parent work's h0C is set. */
void aft_ghostBlinkTask(Task *p)
{
    Info *info = task_getParentWork(p);
    Obj *o;
    if (info->b10 & 1) {
        task_destroy(p);
    } else {
        o = ((Obj *)p->work);
        if (o->h266 == 0) {
            task_destroy(p);
        } else {
            if (!(side_getMemberActor(o->fDC)->f270 & 0x3000)) {
                o->h266 = o->h266 - 1;
                o->f4 = o->f4 - 0.001f;
            }
            o->b2AE = 0;
            o->b2D6 = 0;
            o->b2FE = 0;
            actor_applyCamOffsetX((Actor *)o);
            if (info->h0C & 1) {
                actor_addToDrawQueue(o);
                if (info->b10 & 2) {
                    actor_queueCollision(o);
                }
            }
        }
    }
}
