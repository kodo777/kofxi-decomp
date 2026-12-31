/* Drawing primitives shared by several subsystems. */
#ifndef GFX_H
#define GFX_H

/* one vertex of a flat-shaded polygon in world coordinates (16 bytes), the input of gfx_drawWorldPolygon (it subtracts the
   camera's view origin and queues the polygon: gfx_queuePolygon, or gfx_drawPolygonStub when g_1d11500 is set) */
typedef struct PolyVtx {
    float x;            /* 0x0 (confirmed: gfx_drawWorldPolygon) */
    float y;            /* 0x4 */
    float z;            /* 0x8 depth */
    unsigned int col;   /* 0xC colour 0xAABBGGRR, alpha in the top byte (likely: the HUD gauges or alpha << 24 into it) */
} PolyVtx;

#endif
