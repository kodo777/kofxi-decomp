/* Drawing primitives shared by several subsystems. */
#ifndef GFX_H
#define GFX_H

/* a UI part: a rectangle of the UI texture (12 bytes), as gfx_drawUiPart and its variants read it: the quad is w x h at
   texture (x, y), drawn at priority z */
typedef struct UiPart {
    unsigned short x;           /* 0x00 texture u */
    unsigned short y;           /* 0x02 texture v */
    unsigned short w;           /* 0x04 */
    unsigned short h;           /* 0x06 */
    unsigned char z;            /* 0x08 */
    unsigned char pad9[3];
} UiPart;

/* one vertex of a flat-shaded polygon in world coordinates (16 bytes), the input of gfx_drawWorldPolygon (it subtracts the
   camera's view origin and queues the polygon: gfx_queuePolygon, or gfx_drawPolygonStub when g_1d11500 is set) */
typedef struct PolyVtx {
    float x;            /* 0x0 (confirmed: gfx_drawWorldPolygon) */
    float y;            /* 0x4 */
    float z;            /* 0x8 depth */
    unsigned int col;   /* 0xC colour 0xAABBGGRR, alpha in the top byte (likely: the HUD gauges or alpha << 24 into it) */
} PolyVtx;

#endif
