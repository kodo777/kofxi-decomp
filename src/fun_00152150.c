#include "symbols.h"

typedef struct {
    char pad[0x274];
    unsigned char flags;
} Obj152150;

extern unsigned short stage_outcode(Obj152150 *p);
extern unsigned short cam_outcode(Obj152150 *p);

/* fun_00152150 0x152150, 128 bytes */
/* desc: Combines the stage and camera outcodes and sets object flags for each axis group that is inside bounds. */
unsigned short obj_markInsideBounds(Obj152150 *p)
{
    unsigned short b = stage_outcode(p) | cam_outcode(p);
    if ((b & 0xf0) == 0) {
        p->flags |= 8;
    }
    if ((b & 0xf) == 0) {
        p->flags |= 0x10;
    }
    return b;
}
