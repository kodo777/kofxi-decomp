/* Texture list as passed to the (stubbed) texture bind/load calls: NJS_TEXLIST-like, 12-byte entries (the result loader's slots,
 * FUN_00177cf0 fills one entry per cell, `o += 3` words). Field names after the Ninja library's NJS_TEXNAME/NJS_TEXLIST (likely). */
#ifndef NJTEX_H
#define NJTEX_H
typedef struct NjTexName {
    void *filename;             /* 0x0 */
    unsigned int attr;          /* 0x4 */
    unsigned int texaddr;       /* 0x8 */
} NjTexName;

typedef struct NjTexList {
    NjTexName *textures;        /* 0x0 heap block of nbTexture entries */
    unsigned int nbTexture;     /* 0x4 */
} NjTexList;
#endif
