#include "symbols.h"
#include "camera.h"
#include "port.h"

extern char *side_getPointActor(int p);
extern char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3);

/* com_checkRangeOpDone 0x141510, 800 bytes */
/* desc: Script op completion check that finishes once the distance to the opponent or the camera margin passes the threshold from
 * the character's range list. */
int com_checkRangeOpDone(int unused, int mode, char *a)
{
    char *o = side_getPointActor(*(int *)(a + 0xdc));
    int t;
    int s1;
    int s0;
    int i;
    unsigned char *p;
    int k;
    char *tbl;
    int g;

    if (o == 0) {
        return 0;
    }
    if ((*(unsigned int *)(a + 0x238) & 0x400) || (*(unsigned int *)(a + 0x238) & 0x800)) {
        *(int *)(a + 0x214) = 1;
        return 1;
    }
    k = com_getSituationIndex(a);
    s1 = *(unsigned short *)(a + 0xea);
    s0 = *(unsigned char *)(a + 0xf7);
    tbl = com_getCharRangeList(*(int *)(a + 0xdc), s1, s0, 0);
    if (tbl == 0) {
        return 0;
    }
    p = (unsigned char *)(tbl + *(unsigned short *)(o + 0xea) * 72 + k * 6);
    s1 = 0;
    if (mode != 4) {
        for (s0 = 0; s0 < mode + 1; s0++) {
            s1 = *p++ * 2;
        }
    }
    s0 = math_fabsf(*(short *)o - *(short *)a);
    if (*(int *)(a + 0x208) - 1 == 0) {
        /* port: v0 here still holds o->x - a->x (the subu before math_fabsf, which only touches f0/f12): the PS2 returns the
         * signed X distance, nonzero (done) unless the two stand at the same X. Callers: com_startRangeWaitOp and the
         * script-op table at 0x35DD28, both read it. */
        return PORT_ONLY(*(short *)o - *(short *)a);
    }
    t = com_getStateMoveDirection(a);
    if (t == 2) {
        int x = *(int *)(a + 0x18);
        if (x > 0) {
            t = 0;
        } else if (x < 0) {
            t = 1;
        } else if (*(int *)(a + 0x208) != 0) {
            t = com_getScriptOpMoveDirection(*(unsigned char *)(*(int *)(a + 0x208) - 1));
        } else {
            t = 0;
        }
    }
    if (t == 2) {
        *(int *)(a + 0x214) = 1;
        return 1;
    }
    if (mode != 4) {
        switch (t) {
        case 0:
            if (s0 <= s1) {
                *(int *)(a + 0x214) = 1;
                return 1;
            }
            break;
        case 1:
            if (s0 >= s1) {
                *(int *)(a + 0x214) = 1;
                return 1;
            }
            break;
        }
    }
    if (t == 1 || mode == 4) {
        if (*(unsigned char *)(a + 0x8c) & 2) {
            g = g_cam.marginLeft + 45;
            switch (t) {
            case 0:
                if (*(short *)a >= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            case 1:
                if (*(short *)a <= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            }
        } else {
            g = g_cam.marginRight - 45;
            switch (t) {
            case 0:
                if (*(short *)a <= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            case 1:
                if (*(short *)a >= g) {
                    *(int *)(a + 0x214) = 1;
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
