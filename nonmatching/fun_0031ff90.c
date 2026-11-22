/* NON-MATCHING best attempt: best 99.3%: same size; fixed: int i,j declared first (loop s-regs now s4/s3/s2/s1 as target), second dispatch is switch(s1){case 0..4, default} (gives target 4,3,2,1,0 chain), cases 12-15 have NO cam_clampScrollX (was 32 extra bytes). Remaining: ternary add in cases 6-9,12-15: dsll32 into v1 (ours) vs a0 (target) and addu operand order; if/else statements form is worse (no tail merge, 83.8%), (short) cast on ternary no change. Also needs --rodata 0x403D80 0x403E00 (two 16-entry jump tables jtbl_00403D80/00403DC0). Next: try FUN_0031fb80 return type short/int, or temp var for ternary inside each case */
#include "symbols.h"
#include "camera.h"
#include "scene.h"

typedef struct MemEnt { char pad[0x12]; short s12; char pad2[0x78]; unsigned char b8c; } MemEnt;
typedef struct Ent2 { char pad[0x14]; short s14; } Ent2;
extern MemEnt *side_getMemberField10(int side, int member);
extern MemEnt *FUN_0018a070(int side);
extern int FUN_0031f660(void);
extern int FUN_0031f9f0(void);
extern int FUN_0031fb40(int a);
extern long FUN_0031fb80(int a);
extern int FUN_0031fd50(void);
extern int FUN_0031fea0(int a);
extern int FUN_0031ff10(int a);
extern void FUN_0031f4c0(void);

#define SUBF g_cam.scrollX += (short)((s7->b8c & 2) ? FUN_0031fb80(s7->s12 - 288) : FUN_0031fb80(s7->s12 + 288))
#define ADDF g_cam.scrollX += (short)((s7->b8c & 2) ? FUN_0031fb80(s7->s12 + 288) : FUN_0031fb80(s7->s12 - 288))

/* FUN_0031ff90 0x31FF90, 1840 bytes */
int FUN_0031ff90(void)
{
    int i, j;
    MemEnt *e;
    MemEnt *s7 = 0;
    Ent2 *s8 = 0;
    unsigned char s2 = 0;
    unsigned char s1 = 0;
    short c0, b0;
    Side *sd = g_sides;

    for (i = 0; i < 4; i++, sd++) {
        unsigned char *m = (unsigned char *)sd;
        for (j = 0; j < 3; j++, m += 32) {
            e = side_getMemberField10(i, j);
            if (e != 0) {
                if (!(e->b8c & 8)) {
                    int r = FUN_0031fea0(s2);
                    if (r < FUN_0031fea0(m[0x164])) {
                        s2 = m[0x164];
                        switch (s2) {
                        case 1: case 6: case 8: case 10: case 12: case 14:
                            s7 = side_getMemberField10(i, j);
                            break;
                        case 2: case 7: case 9: case 11: case 13: case 15:
                            s7 = FUN_0018a070(i);
                            break;
                        case 4:
                            c0 = *(short *)(m + 0x166);
                            break;
                        }
                    }
                }
                if (!(e->b8c & 4)) {
                    int r = FUN_0031ff10(s1);
                    if (r < FUN_0031ff10(m[0x165])) {
                        s1 = m[0x165];
                        switch (s1) {
                        case 1:
                            s8 = (Ent2 *)side_getMemberField10(i, j);
                            break;
                        case 2:
                            s8 = (Ent2 *)FUN_0018a070(i);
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
        g_cam.scrollX += FUN_0031f660();
        cam_clampScrollX();
        break;
    case 1:
        g_cam.scrollX += FUN_0031fb80(s7->s12);
        cam_clampScrollX();
        break;
    case 2:
        g_cam.scrollX += FUN_0031fb80(s7->s12);
        cam_clampScrollX();
        break;
    case 3:
        cam_clampScrollX();
        break;
    case 4:
        g_cam.scrollX += FUN_0031fb80(c0);
        cam_clampScrollX();
        break;
    case 5:
        g_cam.scrollX += FUN_0031fd50();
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
        g_cam.scrollX += FUN_0031fb80(s7->s12);
        break;
    case 11:
        g_cam.scrollX += FUN_0031fb80(s7->s12);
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
        g_cam.scrollX += FUN_0031f660();
        cam_clampScrollX();
        break;
    }

    switch (s1) {
    case 0:
        g_cam.scrollY.v += FUN_0031f9f0();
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
        g_cam.scrollY.v += FUN_0031fb40(b0);
        cam_clampScrollY();
        break;
    default:
        g_cam.scrollY.v += FUN_0031f9f0();
        cam_clampScrollY();
        break;
    }
    FUN_0031f4c0();
    return 0;
}
