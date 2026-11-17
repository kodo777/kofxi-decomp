/* NON-MATCHING best attempt: best 95.8%: same size; only diff is scheduling of the 3 delete-char FUN_001271d0 calls (cases 15/16 of the 0x2000 path and pad&0x4000): target computes size (subu/addiu/andi/sll a2) before the g_9e8b10+g_9e9730*0x4B4 base (lbu/li 0x4b4/mult), ours loads lbu g_9e9730 first. Tried inline (u16)(count-g+1)*2, u16 n temp, int n=(u16)(..)*2 temp: all identical. Fixed: 15/16 as switch with case 16 first; g_1dde864 reload in the 0x80 test via volatile cast. Case 0-14 insert path matches with u16 n=count-g before if. Next: try a static inline delete helper, LIST base as a local pointer, or the permuter */
#include "symbols.h"

extern unsigned char g_9e9730;
extern int g_1dde860;
extern int g_1dde864;
extern int g_1dde8b0;
extern int g_1dde8c0;
extern unsigned short g_1dde898;
extern unsigned short g_1dde8a0;
extern unsigned char g_1dde888;
extern int g_3d3700[][8];
extern unsigned short g_3d3760[][8];
extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00336a10(int, int);
extern signed char FUN_003365e0(int, int, int);
extern signed char FUN_003366d0(int, int, int);
extern void FUN_001271d0(void *dst, void *src, int n);
extern void FUN_0033c460(int);

typedef struct ListEnt33d070 {
    short pad0;
    unsigned short count;
    unsigned short v[1];
} ListEnt33d070;

#define LIST ((ListEnt33d070 *)(&g_9e8b10 + g_9e9730 * 0x4B4))

/* FUN_0033d070 0x33D070, 2368 bytes */
void FUN_0033d070(void)
{
    ListEnt33d070 *e = LIST;
    unsigned short pad = FUN_001a3420(g_9e9730, 6, 0);

    g_1dde8a0 = e->v[g_1dde8c8];
    if (g_sides[g_9e9730].memberPtr[g_sides[g_9e9730].b03] == 0) {
        return;
    }
    g_1dde860 = FUN_003366d0((signed char)g_1dde860, 8, (signed char)(g_9e9730 + 1));
    g_1dde864 = FUN_003365e0((signed char)g_1dde864, 3, (signed char)(g_9e9730 + 1));
    if ((pad & 0x20) && g_1dde860 == 7 && g_1dde864 != 0) {
        g_1dde860 = 0;
    } else if ((pad & 0x80) && g_1dde860 == 6 && *(volatile int *)&g_1dde864 != 0) {
        g_1dde860 = 5;
    }

    if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1))) {
        switch (g_3d3700[g_1dde864][g_1dde860]) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
            if (g_1dde8b0 == 0) {
                unsigned short n;
                FUN_0014e3f0(294, 0);
                if (e->count < 599) {
                    e->count++;
                }
                n = e->count - g_1dde8c8;
                if (n) {
                    FUN_001271d0(&LIST->v[g_1dde8c8 + 1], &LIST->v[g_1dde8c8], n * 2);
                }
                e->v[g_1dde8c8] = g_3d3760[g_1dde864][g_1dde860];
                if (g_1dde8c8 < 599) {
                    g_1dde8c8++;
                    if (g_1dde8c8 < 599 && g_1dde8c8 == e->count) {
                        e->v[g_1dde8c8] = 0;
                    }
                }
            } else if (e->count < 600) {
                FUN_0014e3f0(294, 0);
                e->v[g_1dde8c8] = g_3d3760[g_1dde864][g_1dde860];
                if (e->count < 599) {
                    if (g_1dde8c8 == e->count) {
                        e->count++;
                        e->v[e->count] = 0;
                    }
                    g_1dde8c8++;
                }
            }
            break;
        case 15:
        case 16:
            break;
        case 17:
            g_1dde8b0 ^= 1;
            break;
        case 18:
            if (g_1dde8c8 > 0) {
                g_1dde8c8--;
                FUN_0014e3f0(293, 0);
            }
            break;
        case 19:
            if (g_1dde8c8 < e->count) {
                g_1dde8c8++;
                FUN_0014e3f0(293, 0);
            }
            break;
        case 20:
            FUN_0014e3f0(294, 0);
            if (g_1dde8b0 == 0) {
                g_1dde898 = 0;
                g_1dde8a0 = 0;
                FUN_0033c460(0);
            } else {
                g_1dde898 = g_1dde8a0;
                FUN_0033c460(g_1dde8a0);
            }
            g_1dde8c0 = 0;
            g_1dde888 = 1;
            g_1dde818 = 4;
            break;
        case 21:
            g_1dde818 = 1;
            FUN_0014e3f0(294, 0);
            break;
        }
    } else if (pad & 0x2000) {
        switch (g_3d3700[g_1dde864][g_1dde860]) {
        case 16:
            if (e->count > 0 && g_1dde8c8 > 0) {
                FUN_0014e3f0(294, 0);
                if (e->count >= g_1dde8c8) {
                    int n = (unsigned short)(e->count - g_1dde8c8 + 1) * 2;
                    FUN_001271d0(&LIST->v[g_1dde8c8 - 1], &LIST->v[g_1dde8c8], n);
                }
                e->count--;
                g_1dde8c8--;
            }
            break;
        case 15:
            if (e->count > 0) {
                FUN_0014e3f0(294, 0);
                e->count--;
                if (e->count >= g_1dde8c8) {
                    int n = (unsigned short)(e->count - g_1dde8c8 + 1) * 2;
                    FUN_001271d0(&LIST->v[g_1dde8c8], &LIST->v[g_1dde8c8 + 1], n);
                }
            } else {
                e->v[0] = 0;
            }
            if (e->count < g_1dde8c8) {
                g_1dde8c8--;
            }
            break;
        }
    } else if (pad & 0x200) {
        if (g_1dde8c8 < e->count) {
            g_1dde8c8++;
            FUN_0014e3f0(293, 0);
        }
    } else if (pad & 0x100) {
        if (g_1dde8c8 > 0) {
            g_1dde8c8--;
            FUN_0014e3f0(293, 0);
        }
    } else if (pad & 0x800) {
        if (g_1dde8c8 < e->count) {
            FUN_0014e3f0(293, 0);
            g_1dde8c8 += 15;
            if (e->count < g_1dde8c8) {
                g_1dde8c8 = e->count;
            }
        }
    } else if (pad & 0x400) {
        if (g_1dde8c8 > 0) {
            FUN_0014e3f0(293, 0);
            g_1dde8c8 -= 15;
            if (g_1dde8c8 < 0) {
                g_1dde8c8 = 0;
            }
        }
    } else if (pad & 0x4000) {
        if (e->count > 0) {
            FUN_0014e3f0(294, 0);
            e->count--;
            if (e->count >= g_1dde8c8) {
                int n = (unsigned short)(e->count - g_1dde8c8 + 1) * 2;
                FUN_001271d0(&LIST->v[g_1dde8c8], &LIST->v[g_1dde8c8 + 1], n);
            }
        } else {
            e->v[0] = 0;
        }
        if (e->count < g_1dde8c8) {
            g_1dde8c8--;
        }
    } else if (FUN_00336a10(0x1000, (signed char)(g_9e9730 + 1))) {
        g_1dde8b0 ^= 1;
    } else if (FUN_00336a10(0x8000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(294, 0);
        if (g_1dde8b0 == 0) {
            g_1dde898 = 0;
            g_1dde8a0 = 0;
            FUN_0033c460(0);
        } else {
            g_1dde898 = g_1dde8a0;
            FUN_0033c460(g_1dde8a0);
        }
        g_1dde8c0 = 0;
        g_1dde888 = 1;
        g_1dde818 = 4;
    } else if (FUN_00336a10(8, (signed char)(g_9e9730 + 1))) {
        g_1dde818 = 1;
    }
}
