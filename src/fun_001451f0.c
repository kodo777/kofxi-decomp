#include "symbols.h"
#include "camera.h"

typedef struct { unsigned short flag; unsigned short w; } In451;
typedef struct { char pad[2]; short out; char pad2[0x4A - 4]; short unk4A; int unk4C; char pad3[0x94 - 0x50]; float scale; } Out451;

/* bullet_cmdSetYFromBottom 0x1451F0, 192 bytes */
/* desc: Script command that places the object's Y at a scaled offset from the stage or camera bottom margin and zeroes +0x4C. */
int bullet_cmdSetYFromBottom(In451 *a, Out451 *b)
{
    unsigned short n = (unsigned short)((float)a->w * b->scale);
    if (a->flag != 0) {
        b->out = g_stage.marginBottom + n;
    } else {
        b->out = g_cam.marginBottom + n;
    }
    b->unk4C = 0;
    return 2;
}
