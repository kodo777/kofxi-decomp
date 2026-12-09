#include "symbols.h"
#include "charres.h"

/* file_parseCharResSections 0x18EC60, 864 bytes */
/* desc: Takes the loaded character resource block from g_charRes[idx].f78 and fills the entry's section pointers and header values
 * from its tagged offset table. */
void file_parseCharResSections(int unused, unsigned char idx)
{
    unsigned int *d;
    unsigned int n, i;
    unsigned short *s;

    g_charRes[idx].f08 = 0x500;
    g_charRes[idx].f14 = g_charRes[idx].f78;
    g_charRes[idx].f78 = 0;
    d = (unsigned int *)g_charRes[idx].f14;
    n = d[0];
    for (i = 0; i < n; i++) {
        unsigned int w = d[i + 1];
        unsigned int off = w & 0xffffff;
        switch ((unsigned char)(w >> 24)) {
        case 0: g_charRes[idx].f24 = (int)d + off; break;
        case 1: g_charRes[idx].f20 = (int)d + off; break;
        case 2: g_charRes[idx].f40 = (char *)d + off; break;
        case 3: g_charRes[idx].f44 = (int)d + off; break;
        case 4: g_charRes[idx].f28 = (int)d + off; break;
        case 5: g_charRes[idx].f2c = (unsigned short *)((char *)d + off); break;
        case 6: g_charRes[idx].f30 = (int)d + off; break;
        case 7: g_charRes[idx].f34 = (unsigned short *)((char *)d + off); break;
        case 8: g_charRes[idx].f38 = (int)d + off; break;
        case 9: g_charRes[idx].f3c = (unsigned short *)((char *)d + off); break;
        case 10: g_charRes[idx].f18 = (int)d + off; break;
        case 11: g_charRes[idx].f1c = (int)d + off; break;
        case 12:
            s = (unsigned short *)((char *)d + off);
            g_charRes[idx].f6c = s[0];
            g_charRes[idx].f6e = s[1];
            g_charRes[idx].f70 = s[2];
            g_charRes[idx].f72 = s[3];
            g_charRes[idx].f0c = s[4];
            g_charRes[idx].f10 = s[5];
            g_charRes[idx].f74 = s[6];
            break;
        case 22:
            g_charRes[idx].f04 = (unsigned short)g_charRes[idx].f6c;
            g_charRes[idx].f04 = (unsigned short)g_charRes[idx].f6e;
            g_charRes[idx].f00 = (int)d + off;
            break;
        case 13: g_charRes[idx].f50 = (int)d + off; break;
        case 14: g_charRes[idx].f48 = (int)d + off; break;
        case 15: g_charRes[idx].f54 = (int)d + off; break;
        case 16: g_charRes[idx].f4c = (int)d + off; break;
        case 17: g_charRes[idx].f58 = (int)d + off; break;
        case 18: g_charRes[idx].f5c = (unsigned short *)((char *)d + off); break;
        case 19: g_charRes[idx].f60 = (int)d + off; break;
        case 20: g_charRes[idx].f64 = (int)d + off; break;
        }
    }
}
