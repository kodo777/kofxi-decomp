/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define side_getOpponentActor FUN_0018a070_shared_h
#define cam_getScrollStepY FUN_0031fb40_shared_h
#define cam_getMidpointScrollStepX FUN_0031fd50_shared_h
#define cam_getScrollXModePriority FUN_0031fea0_shared_h
#define cam_getScrollYModePriority FUN_0031ff10_shared_h
#define cam_clampScrollX cam_clampScrollX_shared_h
#define cam_clampScrollY cam_clampScrollY_shared_h
#include "symbols.h"
#undef side_getOpponentActor
#undef cam_getScrollStepY
#undef cam_getMidpointScrollStepX
#undef cam_getScrollXModePriority
#undef cam_getScrollYModePriority
#undef cam_clampScrollX
#undef cam_clampScrollY
extern int cam_clampScrollX();   /* called undeclared in this attempt */
extern int cam_clampScrollY();   /* called undeclared in this attempt */
#include "camera.h"
#include "scene.h"

typedef struct MemEnt { char pad[0x12]; short s12; char pad2[0x78]; unsigned char b8c; } MemEnt;
typedef struct Ent2 { char pad[0x14]; short s14; } Ent2;
extern MemEnt *side_getMemberField10(int side, int member);
extern MemEnt *side_getOpponentActor(int side);
extern int cam_getMembersScrollStepX(void);
extern int cam_getMembersScrollStepY(void);
extern int cam_getScrollStepY(int a);
extern long cam_getScrollStepX(int a);
extern int cam_getMidpointScrollStepX(void);
extern int cam_getScrollXModePriority(int a);
extern int cam_getScrollYModePriority(int a);
extern void cam_updateView(void);

#define SUBF st = (short)((s7->b8c & 2) ? cam_getScrollStepX(s7->s12 - 288) : cam_getScrollStepX(s7->s12 + 288)); cur = g_cam.scrollX; g_cam.scrollX = cur + st
#define ADDF st = (short)((s7->b8c & 2) ? cam_getScrollStepX(s7->s12 + 288) : cam_getScrollStepX(s7->s12 - 288)); cur = g_cam.scrollX; g_cam.scrollX = cur + st

/* cam_updateScrollTask 0x31FF90, 1840 bytes */
/* desc: Per-frame camera task of a fight: picks the highest-priority X and Y scroll modes requested by the members, moves and
 * clamps the scroll accordingly and updates the view. */
int cam_updateScrollTask(void)
{
    int i, j;
    MemEnt *e;
    MemEnt *s7 = 0;
    Ent2 *s8 = 0;
    unsigned char s2 = 0;
    unsigned char s1 = 0;
    short c0, b0;
    Side *sd = g_sides;
    short st, cur;

    for (i = 0; i < 4; i++, sd++) {
        unsigned char *m = (unsigned char *)sd;
        for (j = 0; j < 3; j++, m += 32) {
            e = side_getMemberField10(i, j);
            if (e != 0) {
                if (!(e->b8c & 8)) {
                    int r = cam_getScrollXModePriority(s2);
                    if (r < cam_getScrollXModePriority(m[0x164])) {
                        s2 = m[0x164];
                        switch (s2) {
                        case 1: case 6: case 8: case 10: case 12: case 14:
                            s7 = side_getMemberField10(i, j);
                            break;
                        case 2: case 7: case 9: case 11: case 13: case 15:
                            s7 = side_getOpponentActor(i);
                            break;
                        case 4:
                            c0 = *(short *)(m + 0x166);
                            break;
                        }
                    }
                }
                if (!(e->b8c & 4)) {
                    int r = cam_getScrollYModePriority(s1);
                    if (r < cam_getScrollYModePriority(m[0x165])) {
                        s1 = m[0x165];
                        switch (s1) {
                        case 1:
                            s8 = (Ent2 *)side_getMemberField10(i, j);
                            break;
                        case 2:
                            s8 = (Ent2 *)side_getOpponentActor(i);
                            break;
                        case 4:
                            b0 = *(short *)(m + 0x168);
                            break;
                        }
                    }
                }
            }
        }
    }

    switch (s2) {
    case 0:
        g_cam.scrollX += cam_getMembersScrollStepX();
        cam_clampScrollX();
        break;
    case 1:
        g_cam.scrollX += cam_getScrollStepX(s7->s12);
        cam_clampScrollX();
        break;
    case 2:
        g_cam.scrollX += cam_getScrollStepX(s7->s12);
        cam_clampScrollX();
        break;
    case 3:
        cam_clampScrollX();
        break;
    case 4:
        g_cam.scrollX += cam_getScrollStepX(c0);
        cam_clampScrollX();
        break;
    case 5:
        g_cam.scrollX += cam_getMidpointScrollStepX();
        cam_clampScrollX();
        break;
    case 6:
        SUBF;
        cam_clampScrollX();
        break;
    case 7:
        SUBF;
        cam_clampScrollX();
        break;
    case 8:
        ADDF;
        cam_clampScrollX();
        break;
    case 9:
        ADDF;
        cam_clampScrollX();
        break;
    case 10:
        g_cam.scrollX += cam_getScrollStepX(s7->s12);
        break;
    case 11:
        g_cam.scrollX += cam_getScrollStepX(s7->s12);
        break;
    case 12:
        SUBF;
        break;
    case 13:
        SUBF;
        break;
    case 14:
        ADDF;
        break;
    case 15:
        ADDF;
        break;
    default:
        g_cam.scrollX += cam_getMembersScrollStepX();
        cam_clampScrollX();
        break;
    }

    switch (s1) {
    case 0:
        g_cam.scrollY.v += cam_getMembersScrollStepY();
        cam_clampScrollY();
        break;
    case 1:
        g_cam.scrollY.v = s8->s14 - 240;
        cam_clampScrollY();
        break;
    case 2:
        g_cam.scrollY.v = s8->s14 - 240;
        cam_clampScrollY();
        break;
    case 3:
        cam_clampScrollY();
        break;
    case 4:
        g_cam.scrollY.v += cam_getScrollStepY(b0);
        cam_clampScrollY();
        break;
    default:
        g_cam.scrollY.v += cam_getMembersScrollStepY();
        cam_clampScrollY();
        break;
    }
    cam_updateView();
    return 0;
}
