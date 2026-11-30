#include "symbols.h"

extern void stage_drawPanelQuad(void *obj, void *p, unsigned char c, float x, float y, int flag);

/* stage_drawObjectPartQuad 0x152790, 32 bytes */
/* desc: Draws the object's part quad using the object's layer and scale. */
void stage_drawObjectPartQuad(char *obj)
{
    stage_drawPanelQuad(obj, obj + 0x8c, *(unsigned char *)(obj + 0x79), *(float *)(obj + 0x7c), *(float *)(obj + 0x80), 1);
}
