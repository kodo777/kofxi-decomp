#include "symbols.h"
#include "port.h"

extern unsigned short *actor_getCharAnimAttrTable(unsigned short);
PORT_FIX(extern char s_361f50[];)

/* actor_getAnimAttrType 0x164B90, 208 bytes */
/* desc: maps the high nibble of a per-character per-animation data byte through a table */
unsigned char actor_getAnimAttrType(int a, unsigned char b, unsigned short c)
{
    unsigned char r = 0;
    char tbl[16] = { 0, 16, 32, 48, 64, 80, 96, 16, 16, 0, 16, 16, 0, 0, 0, 0 };
    int k = c + 0x50;
    unsigned short *p;
    PORT_FIX(port_regT0 = s_361f50;)   /* the tbl copy loop leaves t0 just past its initializer at 0x361F40: s_361f50 */
    p = actor_getCharAnimAttrTable(a);
    if (p != 0) {
        int off = p[b];
        unsigned char *q;
        if (off == 0xffff) {
            off = p[0];
        }
        q = (unsigned char *)p + off;
        r = *(q + *(unsigned short *)q + k);
    }
    return tbl[(r & 0xf0) >> 4];
}
