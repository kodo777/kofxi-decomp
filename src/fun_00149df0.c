#include "symbols.h"
extern int actor_isOpponentInRangeX(char *, unsigned short *);

extern char *actor_getOwnerActor(char *);
extern int actor_isPastOpponentOffsetX(char *, unsigned short *);
extern int bullet_isPastTopEdge(char *, int, unsigned short);
extern int bullet_isPastBottomEdge(char *, int, unsigned short);
extern int bullet_isPastBackEdge(char *, int, unsigned short);
extern int bullet_isPastFrontEdge(char *, int, unsigned short);
extern char *side_getPointActor(int);

#define W(o, off) (*(int *)((o) + (off)))
#define H(o, off) (*(unsigned short *)((o) + (off)))

#define SETI(o, n, bit)                                  \
    if ((n) == 0xffff) W(o, 0x410) = W(o, 0x410) | (bit); \
    else W(o, 0x410) = W(o, 0x410) & ~(bit);             \
    return (short)(n);

#define SETH(o, n, bit)                                  \
    if ((n) == 0xffff) H(o, 0x46c) = H(o, 0x46c) | (bit); \
    else H(o, 0x46c) = H(o, 0x46c) & (0xffff ^ (bit));   \
    return (short)(n);

/* desc: Tests the branch-request flags against the actor's current conditions and returns the first matching branch id, or -1. */
short actor_checkFlagBranches(char *o)
{
    char *p;
    unsigned short n;
    unsigned short *q;
    int t;
    int x;
    unsigned short y;

    W(o, 0x410) = W(o, 0x410) & 0x7ff;
    H(o, 0x46c) = *(unsigned char *)(o + 0x46c);
    W(o, 0x474) = 0;
    p = actor_getOwnerActor(o);

    if (W(o, 0xdc) & 0x1e0bc00) {
        if (W(o, 0x410) & 0x10) {
            if (W(p, 0x494) & 1) {
                n = H(o, 0x41c);
                SETI(o, n, 0x200000)
            }
        }
        if (W(o, 0x410) & 0x20) {
            if (W(p, 0x494) & 0x200) {
                n = H(o, 0x41e);
                SETI(o, n, 0x400000)
            }
        }
        if (W(o, 0x410) & 0x40) {
            t = W(p, 0x494);
            if ((t & 0x20000) && (t & 0x80000)) {
                n = H(o, 0x420);
                SETI(o, n, 0x800000)
            }
        }
        if (W(o, 0x410) & 0x80) {
            t = W(p, 0x494);
            if ((t & 0x20000) && !(t & 0x80000) && !(t & 0x100000) && !(t & 0x200000)) {
                n = H(o, 0x422);
                SETI(o, n, 0x1000000)
            }
        }
    }

    if (W(o, 0x494) & 0x8000000) return -1;

    if (W(o, 0x410) & 1) {
        if (W(o, 0x494) & 1) {
            n = H(o, 0x414);
            SETI(o, n, 0x20000)
        }
    }
    if (W(o, 0x410) & 2) {
        if (W(o, 0x494) & 0x200) {
            n = H(o, 0x416);
            SETI(o, n, 0x40000)
        }
    }
    if (W(o, 0x410) & 4) {
        t = W(o, 0x494);
        if ((t & 0x20000) && (t & 0x80000)) {
            n = H(o, 0x418);
            SETI(o, n, 0x80000)
        }
    }
    if (W(o, 0x410) & 8) {
        t = W(o, 0x494);
        if ((t & 0x20000) && !(t & 0x80000) && !(t & 0x100000) && !(t & 0x200000) && !(t & 0x8000000)) {
            n = H(o, 0x41a);
            SETI(o, n, 0x100000)
        }
    }
    if (W(o, 0x410) & 0x100) {
        if (W(o, 0x494) & 0x2000000) {
            n = H(o, 0x424);
            SETI(o, n, 0x2000000)
        }
    }
    if (W(o, 0x410) & 0x400) {
        if (W(o, 0x494) & 0x200000) {
            n = H(o, 0x428);
            SETI(o, n, 0x8000000)
        }
    }
    if (W(o, 0x410) & 0x200) {
        if (W(o, 0x494) & 0x100000) {
            n = H(o, 0x426);
            SETI(o, n, 0x4000000)
        }
    }

    if (W(o, 0x470) & 1) {
        q = *(unsigned short **)(o + 0x478);
        if (actor_isOpponentInRangeX(o, q)) {
            n = *q;
            if (n == 0xffff) W(o, 0x474) = W(o, 0x474) | 1;
            else W(o, 0x474) = W(o, 0x474) & ~1;
            return (short)n;
        }
    }
    if (W(o, 0x470) & 2) {
        q = *(unsigned short **)(o + 0x47c);
        if (actor_isPastOpponentOffsetX(o, q)) {
            n = *q;
            if (n == 0xffff) W(o, 0x474) = W(o, 0x474) | 2;
            else W(o, 0x474) = W(o, 0x474) & ~2;
            return (short)n;
        }
    }

    if (H(o, 0x46c) & 1) {
        n = H(o, 0x43c);
        if (bullet_isPastTopEdge(o, H(o, 0x43e), H(o, 0x440))) { SETH(o, n, 0x100) }
    }
    if (H(o, 0x46c) & 2) {
        n = H(o, 0x442);
        if (bullet_isPastBottomEdge(o, H(o, 0x444), H(o, 0x446))) { SETH(o, n, 0x200) }
    }
    if (H(o, 0x46c) & 4) {
        n = H(o, 0x448);
        if (bullet_isPastBackEdge(o, H(o, 0x44a), H(o, 0x44c))) { SETH(o, n, 0x400) }
    }
    if (H(o, 0x46c) & 8) {
        n = H(o, 0x44e);
        if (bullet_isPastFrontEdge(o, H(o, 0x450), H(o, 0x452))) { SETH(o, n, 0x800) }
    }
    if (H(o, 0x46c) & 0x10) {
        n = H(o, 0x454);
        x = H(o, 0x456); y = H(o, 0x458);
        if (bullet_isPastTopEdge(side_getPointActor(W(o, 0xdc)), x, y)) { SETH(o, n, 0x1000) }
    }
    if (H(o, 0x46c) & 0x20) {
        n = H(o, 0x45a);
        x = H(o, 0x45c); y = H(o, 0x45e);
        if (bullet_isPastBottomEdge(side_getPointActor(W(o, 0xdc)), x, y)) { SETH(o, n, 0x2000) }
    }
    if (H(o, 0x46c) & 0x40) {
        n = H(o, 0x460);
        x = H(o, 0x462); y = H(o, 0x464);
        if (bullet_isPastBackEdge(side_getPointActor(W(o, 0xdc)), x, y)) { SETH(o, n, 0x4000) }
    }
    if (H(o, 0x46c) & 0x80) {
        n = H(o, 0x466);
        x = H(o, 0x468); y = H(o, 0x46a);
        if (bullet_isPastFrontEdge(side_getPointActor(W(o, 0xdc)), x, y)) { SETH(o, n, 0x8000) }
    }
    return -1;
}
