#include "symbols.h"
extern int side_getPartnerCallMember(void *p);

/* side_takePartnerCallRequest 0x185330, 208 bytes */
/* desc: Consumes the current actor's request bits 0x1800000 and returns them encoded, or -1. */
short side_takePartnerCallRequest(unsigned char *arg0)
{
    int *e = g_sides[*arg0].memberPtr[g_sides[*arg0].b03];
    char *p;
    p = (char *)e[4];
    if (e == 0) {
        return -1;
    }
    if (p == 0) {
        return -1;
    }
    if (*(int *)(p + 0x498) & 0x1800000) {
        int a = side_getPartnerCallType(p) & 0xff;
        int b = side_getPartnerCallMember(p) & 0xff;
        short r = (a & 0xff) | b;
        *(int *)(p + 0x498) &= 0xFE7FFFFF;
        return r;
    }
    return -1;
}
