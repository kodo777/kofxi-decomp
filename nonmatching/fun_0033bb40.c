/* NON-MATCHING best attempt: no gain: unsigned int gv variant for g_1dde8a0 stays 99.0%, same a1/a0 swap. */
/* NON-MATCHING best attempt: no further gain beyond 99.0%: local gv as unsigned short/int/uint/register/long (condition chain or all reads) stays 97.8-99.0%; g_1dde8a0 remains a1 vs target a0. */
/* NON-MATCHING best attempt: best 99.0%: D_ labels for table offsets + inline (g_1dde8a0 & 2) conditions. No gain from removing unused b, inline a, a as uchar/separate assignment, local gv for conditions/all reads, or j as long/unsigned/short; g stays a1 vs target a0 and j addiu vs daddiu. */
/* NON-MATCHING best attempt: best 99.0% (was 98.8%): use original D_003D317C/31A0/31AC/3260/326C/3278/3284/32D8 symbol names for D_3D30B0+offset expressions, fixing all reloc names. Remaining: g_1dde8a0 in a1 vs target a0 (whole a/b condition chain), daddiu vs addiu for j=1, slti v0 vs at in loop4 and one nop; local gv and j type variants did not improve. */
/* NON-MATCHING best attempt: best 98.8% (was 98.2%): inline (g_1dde8a0 & 2) at the second/third b conditions and final else-if instead of reusing local b; fixes b CSE branch offsets (98.2->98.8). Left: g_1dde8a0 in a1 vs target a0, D_003D3260.. reloc symbol names vs D_3D30B0+off, daddiu vs addiu for j=1, loop4 slt at/v0 swap and one nop. */
/* NON-MATCHING best attempt: best 98.2%: int i,j counters with (unsigned short) casts at every use and j=(unsigned short)(j+1) (94.2 -> 95.3%: target keeps raw j/i in s3/s2, andi at each use), i=j init in loop 1, a separate unsigned short k for the switch draw index plus j++ before i++ in loops 1/2b (95.3 -> 98.2%). Left: g_1dde8a0 sits in a1 (target a0) in the a/b condition chain and target has one extra 'andi v1,a0,2' there (b recomputed, not CSE'd: try g_1dde8a0 & 2 inline at its second use, which also fixes all the +4 branch offsets); loop 1 j=1 is daddiu in target (addiu ours); one extra nop at word 218 (loop 2b entry); loop 4 bound compares t-g_1dde8c8 with regs swapped (slt at,v1,v0). */
#include "symbols.h"
#include "port.h"

extern char D_3D30B0[];
extern char D_003D317C[], D_003D31A0[], D_003D31AC[], D_003D3260[], D_003D326C[], D_003D3278[], D_003D3284[], D_003D32D8[];
extern unsigned short g_1dde8a0;
extern unsigned char g_1dde888;
extern int g_1dde8c0;
extern unsigned char g_9e9730;
extern unsigned short D_3D33A8[];
extern unsigned short D_3D3460[];
extern unsigned short D_3D3410[];
extern char D_3D3480[];
extern char D_3D35C0[];
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, unsigned char);
extern void FUN_0033c460(); /* old-style on purpose: one call passes nothing (port.h PORT_ONLY) */

/* FUN_0033bb40 0x33BB40, 1728 bytes */
struct L33 { unsigned short a, cnt, e[1]; };
#pragma push
#pragma opt_unpromotetypes on
static inline void drawBtn(unsigned short i)
{
    int x = D_3D3410[i * 4];
    int y = D_3D3410[i * 4 + 2];
    gfx_drawUiPart(D_3D30B0 + D_3D3460[i] * 12, x, y);
    if (g_1dde818 == 3) {
        FUN_003396f0((unsigned short)x + 36, (unsigned short)y, D_3D35C0 + i * 32, 0);
    } else {
        FUN_003396f0((unsigned short)x + 36, (unsigned short)y, D_3D3480 + i * 32, 0);
    }
}
void FUN_0033bb40(struct L33 *p, unsigned char flag)
{
    unsigned char pct;
    unsigned short n, x, y;
    int i, j;
    unsigned int m = (unsigned int)g_9bda70 % 30;
    pct = (m * 255) / 30;

    if (g_1dde888 == 0) {
        g_1dde8a0 = p->e[g_1dde8c8];
    }
    if ((g_1dde8a0 & 0xff) && (g_1dde8a0 & 0x3f00)) {
        gfx_drawUiPart(D_003D3260, 304, 24);
        if (!(flag & 0xff)) {
            FUN_0033c460(g_1dde8a0);
        }
        flag = 1;
    } else if ((g_1dde8a0 & 0xff) != 0) {
        unsigned short v;
        int a = g_1dde8a0 & 1, b = g_1dde8a0 & 2;
        if (a && (g_1dde8a0 & 8)) v = 23;
        else if ((g_1dde8a0 & 2) && (g_1dde8a0 & 8)) v = 25;
        else if ((g_1dde8a0 & 2) && (g_1dde8a0 & 4)) v = 27;
        else if (a && (g_1dde8a0 & 4)) v = 29;
        else if (a) v = 22;
        else if (g_1dde8a0 & 8) v = 24;
        else if (g_1dde8a0 & 2) v = 26;
        else if (g_1dde8a0 & 4) v = 28;
        else v = 37;
        gfx_drawUiPart(D_3D30B0 + (v & 0xffff) * 12, 304, 24);
    } else {
        unsigned short k;
        switch (g_1dde8a0 & 0x3f00) {
        case 0x100: k = 31; goto draw;
        case 0x200: k = 33; goto draw;
        case 0x400: k = 30; goto draw;
        case 0x800: k = 32; goto draw;
        case 0x1000: k = 34; goto draw;
        case 0x2000: k = 35; goto draw;
        default:
            k = 36;
            if (!(flag & 0xff)) {
                /* the original passes no argument: FUN_0033c460 gets whatever gfx_drawUiPart left in a0 (it compares the low
                   byte with a table); the port passes 0, as FUN_0033d070's default case does */
                FUN_0033c460(PORT_ONLY(0));
            }
            flag = 1;
        draw:
            gfx_drawUiPart(D_3D30B0 + k * 12, 304, 24);
            break;
        case 0:
            gfx_drawUiPart(D_003D326C, 304, 24);
            break;
        }
    }
    if (flag) {
        gfx_drawUiPart(D_003D31A0, 336, 48);
        practice_drawInputIcon((unsigned char)g_1dde8a0, 352, 48, 1);
        j = 1;
        if (g_1dde888 != 0) {
            i = j;
            do {
                practice_drawInputIcon(g_3d33b8[(&g_1dde890)[(unsigned short)i]], (unsigned short)j * 16 + 352, 48, 1);
                j = (unsigned short)(j + 1);
                i = (unsigned short)(i + 1);
            } while (i < 6);
        } else {
            i = 0;
            do {
                int t = g_1dde8a0 & D_3D33A8[(unsigned short)i];
                if (t) {
                    practice_drawInputIcon(t & 0xffff, (unsigned short)j * 16 + 352, 48, 1);
                    j = (unsigned short)(j + 1);
                }
                i = (unsigned short)(i + 1);
            } while (i < 6);
            i = (unsigned short)j;
            if (i < 6) {
                do {
                    practice_drawInputIcon(0, (unsigned short)j * 16 + 352, 48, 1);
                    j = (unsigned short)(j + 1);
                    i = (unsigned short)(i + 1);
                } while (i <= 5);
            }
        }
        gfx_drawUiPart(D_003D31AC, (((unsigned short)j + 1) & 0xffff) * 16 + 336, 48);
    }
    gfx_drawUiPart(D_003D3278, 272, 24);
    gfx_drawUiPart(D_003D3284, 336, 24);
    {
        int c = g_1dde8c8;
        if (c >= 14) n = 14;
        else if (c > 0) n = c;
        else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->e[g_1dde8c8 - 1 - (unsigned short)j], 280 - (unsigned short)j * 16, 32, 0);
            j = (unsigned short)(j + 1);
        } while (j < n);
    }
    {
        unsigned short t = p->cnt;
        if (t >= g_1dde8c8) {
            n = t - g_1dde8c8;
            if (n >= 16) n = 15;
        } else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->e[g_1dde8c8 + (unsigned short)j + 1], (unsigned short)j * 16 + 344, 32, 0);
            j = (unsigned short)(j + 1);
        } while (j < n);
    }
    gfx_drawUiPart(D_3D30B0 + 0xc0, 16, 32);
    gfx_drawUiPart(D_3D30B0 + 0xc0, 32, 32);
    gfx_drawUiPart(D_003D317C, 608, 32);
    gfx_drawUiPart(D_003D317C, 592, 32);
    if (*(unsigned char *)(&g_9e8af0 + g_9e9730 * 12) != 3 && g_1dde888 != 0) {
        gfx_drawUiPartAlpha(D_003D32D8, g_1dde8c0 * 16 + 352, 64, pct);
    }
    j = 0;
    do {
        drawBtn((unsigned short)j);
        j = (unsigned short)(j + 1);
    } while (j < 10);
}
#pragma pop

