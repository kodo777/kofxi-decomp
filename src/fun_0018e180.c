#include "symbols.h"

extern unsigned short *FUN_0018e310(unsigned char a, unsigned char b);

/* FUN_0018e180 0x18E180, 352 bytes */
unsigned char FUN_0018e180(int f, int id, int idx, int off, int t)
{
    unsigned short *p;
    int o;
    switch (t & 0xff) {
    case 0:
        if (f & 0x8300) {
            p = FUN_0018e310(id & 0xff, 0);
            if (p) {
                o = p[idx & 0xff];
                if (o == 0xffff) o = p[0];
                return *((unsigned char *)(o + (char *)p) + (off & 0xffff));
            }
        } else if (f & 0x600c00) {
            p = FUN_0018e310(id & 0xff, 1);
            if (p) return *((unsigned char *)p + (off & 0xffff));
        } else return 0;
        break;
    case 1:
        if (f & 0x8300) {
            p = FUN_0018e310(id & 0xff, 2);
            if (p) {
                o = p[idx & 0xff];
                if (o == 0xffff) o = p[0];
                return *((unsigned char *)(o + (char *)p) + (off & 0xffff));
            }
        } else if (f & 0x600c00) {
            p = FUN_0018e310(id & 0xff, 3);
            if (p) return *((unsigned char *)p + (off & 0xffff));
        } else return 0;
        break;
    }
    return 0;
}
