#include "symbols.h"

extern unsigned short *actor_getCharFrameAttrEntry(unsigned char a, unsigned char b);

/* actor_getAnimFrameAttr 0x18E180, 352 bytes */
/* desc: Reads the per-frame byte of the character's animation attribute table selected by the id flags, animation index and frame. */
unsigned char actor_getAnimFrameAttr(int f, int id, int idx, int off, int t)
{
    unsigned short *p;
    int o;
    switch (t & 0xff) {
    case 0:
        if (f & 0x8300) {
            p = actor_getCharFrameAttrEntry(id & 0xff, 0);
            if (p) {
                o = p[idx & 0xff];
                if (o == 0xffff) o = p[0];
                return *((unsigned char *)(o + (char *)p) + (off & 0xffff));
            }
        } else if (f & 0x600c00) {
            p = actor_getCharFrameAttrEntry(id & 0xff, 1);
            if (p) return *((unsigned char *)p + (off & 0xffff));
        } else return 0;
        break;
    case 1:
        if (f & 0x8300) {
            p = actor_getCharFrameAttrEntry(id & 0xff, 2);
            if (p) {
                o = p[idx & 0xff];
                if (o == 0xffff) o = p[0];
                return *((unsigned char *)(o + (char *)p) + (off & 0xffff));
            }
        } else if (f & 0x600c00) {
            p = actor_getCharFrameAttrEntry(id & 0xff, 3);
            if (p) return *((unsigned char *)p + (off & 0xffff));
        } else return 0;
        break;
    }
    return 0;
}
