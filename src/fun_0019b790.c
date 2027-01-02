#include "symbols.h"
#include "port.h"
extern char s_3deef8[];
extern char s_3def00[];
extern char s_3def28[];
extern char s_3def38[];
extern signed char g_9bd570;
extern signed char g_9bd568;
typedef struct { int f0; int i4; char b8; char pad9[3]; int iC; } G500;
#define P530 ((char *)&g_9bd530)
extern int g_9bd4d8;
extern int g_9bd4e0;
extern int g_9bd4e8;
extern int g_9bd4f0;
extern int g_9bd520;
extern unsigned char g_9bd578;
extern signed char g_9bd4f8;
#define BODY41 \
    g->iC = g_9bd4d8; \
    g_9bd4d8 = 0; \
    g->i4 = 1; \
    g->f0 = 0x40800000; \
    g_9bd4f8 = 1; \
    g->b8 = 0; \
    task_destroy(arg);
typedef struct TaskData { char b0; char b1; char b2; } TaskData;
extern char s_3def48[];
extern int g_9bd510;
extern int g_9bd430[];
/* K&R-style, as its definition (0x19C130) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define sys_getFrameElapsedMs FUN_001a04b0_shared_h
#undef sys_getFrameElapsedMs
typedef struct {
    int pad0, pad4, pad8;
    int off;
    short w;
    short h;
    unsigned char cnt;
    unsigned char cnt2;
    unsigned short fmt;
    unsigned char pad[2];
} Img;
typedef struct { int *p; unsigned int n; } Out;
#include "settings.h"
typedef struct { int a, b, c; } TblEnt366090;
extern TblEnt366090 g_366090[];
/* 0x366090 */
extern int FUN_0012e610(char *buf, int a, char *ap);
extern void gfx_queuePrintf(int a, int b, char *buf);
extern void gfx_bindTextureStub(void *p);
extern void gfx_setPaletteBankStub(int a, int b);
extern void pool_freeBlockCoalesce(int p);
extern void file_resetLoadStatus(void);
extern int FUN_00199510(int a, int *b, int c);
extern void file_createLoadFileTask(int a0, int *out, int *a2);
extern int FUN_0019c130();
extern void gfx_setTextureInfoStub(int a, int b, int c, int d, int e);
extern void gfx_loadTextureStub(int a, int b, int c, int d);
extern double sys_getFrameElapsedMs(void);
int gfx_loadFixFont(void);
void gfx_setStringColor(int a);
int gfx_queuePrintfFormatted(int a0, ...);
int gfx_drawStringf(int a0, ...);
void file_createMesFontLoadTask(void);
void file_loadMesFontTask(void *arg);
void file_createMesDataLoadTask(char arg);
void file_loadMesDataTask(void *arg);
int file_stepLoadMesFile(int a0, unsigned char a1);
int gfx_stepUploadMesImage(int a, int b, int c, int d);
char FUN_0019c100(void);
int file_getMesDataId(unsigned char i);

/* gfx_loadFixFont 0x19B790, 112 bytes */
/* desc: Loads "fix.pvp", sets up its texture and palette, and resets the string color setting. */
int gfx_loadFixFont(void)
{
    int r = gfx_registerImageStub(s_3def10, s_3660a8);
    gfx_setPaletteFormatStub(g_3660ac);
    gfx_uploadPaletteStub(0, g_3660b2, g_9bd540);
    gfx_setStringColor(-1);
    return r;
}
/* gfx_setStringColor 0x19B800, 16 bytes */
/* desc: Stores the value that callers set to -1 just before drawing strings. */
void gfx_setStringColor(int a)
{
    g_9bd560 = a;
}
/* gfx_queuePrintfFormatted 0x19B810, 176 bytes */
/* desc: formats a variable argument string into a buffer and queues it for printing at the given position */
int gfx_queuePrintfFormatted(int a0, ...)
{
    char buf[0x78];
    int r;
    char *ap = PORT_VA_PTR(a0);
    int x = *(int *)((ap += 8) - 8);
    int y = *(int *)((ap += 8) - 8);
    r = FUN_0012e610(buf, y, ap);
    gfx_queuePrintf(a0, x, buf);
    return r;
}
/* gfx_drawStringf 0x19B8C0, 176 bytes */
/* desc: Formats a printf-style string into a buffer and draws it at the given position. */
int gfx_drawStringf(int a0, ...)
{
    char buf[0x78];
    int r;
    char *ap = PORT_VA_PTR(a0);
    int x = *(int *)((ap += 8) - 8);
    int y;
    ap += 16;
    y = *(int *)((ap += 8) - 8);
    r = FUN_0012e610(buf, y, ap);
    gfx_queuePrintf(a0, x, buf);
    return r;
}
/* file_createMesFontLoadTask 0x19B970, 144 bytes */
/* desc: Resets the message font globals and creates the "MES FONT LOAD" task. */
void file_createMesFontLoadTask(void)
{
    Task *t;
    g_9bd580 = 15.0f;
    g_9bd4f8 = 0;
    g_9bd520 = 0;
    g_9bd524 = 0;
    g_9bd528 = 0;
    g_9bd52c = 0;
    t = task_create(file_loadMesFontTask, s_3def18, 4, 3, 0);
    if (t != 0) {
        char *d = t->work;
        d[1] = 0;
        d[0] = 0;
    } else {
        g_9bd4f8 = -1;
    }
}
/* file_loadMesFontTask 0x19BA00, 1040 bytes */
/* desc: Task that loads the message font file chosen by the language setting, uploads its image and loads the glyph cut table. */
void file_loadMesFontTask(void *arg)
{
    unsigned char *st = *(unsigned char **)((char *)arg + 16);
    G500 *g = (G500 *)&g_9bd500;
    signed char r;

    switch (st[1]) {
    case 0:
        if (g_settings.b07 == 0)
            st[1] = 0x20;
        else
            st[1] = 0x30;
        break;
    case 0x20:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x21;
    case 0x21:
        r = file_stepLoadMesFile((int)s_3def28, 0);
        g_9bd570 = r;
        if (r == 1) st[1] = 0x22;
        break;
    case 0x22:
        file_resetLoadStatus();
        g_9bd568 = 0;
        g_9bd4e8 = 0;
        g_9bd4f0 = 0;
        g_9bd578 = 0;
        st[1] = 0x23;
    case 0x23:
        r = gfx_stepUploadMesImage((int)P530, 6, 16, 0);
        g_9bd568 = r;
        if (r == 1) {
            g_9bd520 = g_9bd4e0;
            g_9bd4e0 = 0;
            gfx_bindTextureStub(P530);
            gfx_setPaletteBankStub(0, 6);
            st[1] = 0x40;
        }
        break;
    case 0x30:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x31;
    case 0x31:
        r = file_stepLoadMesFile((int)s_3def38, 0);
        g_9bd570 = r;
        if (r == 1) st[1] = 0x32;
        break;
    case 0x32:
        file_resetLoadStatus();
        g_9bd568 = 0;
        g_9bd4e8 = 0;
        g_9bd4f0 = 0;
        g_9bd578 = 0;
        st[1] = 0x33;
    case 0x33:
        r = gfx_stepUploadMesImage((int)P530, 6, 16, 0);
        g_9bd568 = r;
        if (r == 1) {
            g_9bd520 = g_9bd4e0;
            g_9bd4e0 = 0;
            pool_freeBlockCoalesce(g_9bd520);
            g_9bd520 = 0;
            gfx_bindTextureStub(P530);
            gfx_setPaletteBankStub(0, 6);
            st[1] = 0x50;
        }
        break;
    case 0x40:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x41;
    case 0x41:
        r = file_stepLoadMesFile((int)s_3def00, 1);
        g_9bd570 = r;
        if (r == 1) {
            BODY41
        }
        break;
    case 0x50:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x51;
    case 0x51:
        r = file_stepLoadMesFile((int)s_3deef8, 1);
        g_9bd570 = r;
        if (r == 1) {
            BODY41
        }
        break;
    }
}
/* file_createMesDataLoadTask 0x19BE10, 96 bytes */
/* desc: Creates the "MES DATA LOAD" task for the given message data index. */
void file_createMesDataLoadTask(char arg)
{
    TaskData *d;
    g_9bd4f8 = 0;
    d = task_create(file_loadMesDataTask, s_3def48, 4, 3, 0)->work;
    d->b1 = 0;
    d->b0 = 0;
    d->b2 = arg;
}
/* file_loadMesDataTask 0x19BE70, 224 bytes */
/* desc: task that loads the language-specific message data file and publishes its buffer */
void file_loadMesDataTask(void *arg)
{
    struct { char pad[1]; unsigned char st; unsigned char idx; } *p = *(void **)((char *)arg + 0x10);
    int t;

    switch (p->st) {
    case 0:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        p->st = 1;
    case 1:
        g_9bd570 = file_stepLoadMesFile(file_getMesDataId(p->idx), 1);
        if (g_9bd570 == 1) {
            t = g_9bd4d8;
            g_9bd510 = t;
            g_9bd4d8 = 0;
            g_9bd514 = t;
            g_9bd4f8 = 1;
            task_destroy(arg);
        }
    }
}
/* file_stepLoadMesFile 0x19BF50, 272 bytes */
/* desc: Steps the load of a message or font file into a buffer, optionally unpacking it, and returns 1 when finished. */
int file_stepLoadMesFile(int a0, unsigned char a1)
{
    if (file_getLoadStatus(0, 0) == -1) {
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        file_createLoadFileTask(a0, g_9bd430, &g_9bd4d8);
    }
    if (file_getLoadStatus(0, 0) == -6) {
        if (a1 == 0) {
            if (FUN_00199510(g_9bd4d8, &g_9bd4e0, 10000) != 0) {
                file_resetLoadStatus();
                if (g_9bd4d8 != 0) {
                    pool_freeBlockCoalesce(g_9bd4d8);
                    g_9bd4d8 = 0;
                }
                return 1;
            }
        } else {
            file_resetLoadStatus();
            return 1;
        }
    }
    return 0;
}
/* gfx_stepUploadMesImage 0x19C060, 160 bytes */
/* desc: Once no load is pending, steps the image upload of the loaded message font data and returns 1 when finished. */
int gfx_stepUploadMesImage(int a, int b, int c, int d)
{
    if (file_getLoadStatus(0, 0) == -1) {
        if (FUN_0019c130(g_9bd4e0, a, b, c, d) != 0) {
            return 1;
        }
    }
    return 0;
}
#pragma push
#pragma opt_rebuildconditionals off
#pragma opt_foldconstants off
/* FUN_0019c100 0x19C100, 48 bytes */
char FUN_0019c100(void)
{
    int r = 1;

    if (g_9bd4f8 != r) {
        if (g_9bd4f8 != 0) {
            return -1;
        }
        return 0;
    }
    return r;
}
#pragma pop
/* FUN_0019c130 0x19C130, 720 bytes */
int FUN_0019c130(a, b, c, d, e)   /* K&R-style definition: its caller (0x19C060) passes the image and the texture list as ints */
    Img *a;
    Out *b;
    int c;
    int d;
    int e;
{
    int r;
    if (g_9bd578 == 0) {
        int flags;
        int stride;
        int i;
        int k;
        g_9bd578 = 1;
        if (g_9bd4f0 == 0) {
            g_9bd4f0 = heap_allocFirstFit64(a->cnt2 * (a->cnt * 12));
        }
        if (g_9bd4e8 == 0) {
            g_9bd4e8 = heap_allocFirstFit64(a->cnt2 * (a->cnt * 36));
        }
        if (g_9bd4f0 != 0) {
        gfx_loadImagePalette((char *)a, c, 0);
        b->p = (int *)g_9bd4f0;
        b->n = a->cnt * a->cnt2;
        if (a->w == a->h) {
            flags = ((unsigned char *)a)[24] | 0x100;
        } else {
            flags = ((unsigned char *)a)[24] | 0x900;
        }
        switch (a->fmt) {
        case 0:
            stride = a->w * a->h * 2;
            break;
        case 0x10:
            stride = a->w * a->h;
            flags |= 0x500;
            break;
        case 0x100:
            stride = a->w * a->h;
            flags |= 0x700;
            break;
        }
        gfx_bindTextureStub(b);
        i = 0;
        if (b->n != 0) {
            k = d + e;
            do {
                gfx_setTextureInfoStub(g_9bd4e8 + i * 36, (int)a + a->off + i * stride, flags, a->w, a->h);
                gfx_loadTextureStub(g_9bd4f0 + i * 12, g_9bd4e8 + i * 36, i + k, 0x40800000);
                i++;
            } while (i < b->n);
        }
        *(int *)(b->p + 2) = (int)a;
        } else {
            return 0;
        }
    }
    r = 0;
    if ((unsigned int)sys_getFrameElapsedMs() < 14) {
        do {
            r = gfx_pollTextureLoadStub(b);
            if (r == -1) {
                r = gfx_pollTextureLoadStub(b);
            }
        } while (r != 1 && (unsigned int)sys_getFrameElapsedMs() < 14);
    }
    if (r == 0) {
        return 0;
    }
    if (g_9bd4e8 != 0) {
        pool_freeBlockCoalesce(g_9bd4e8);
        g_9bd4e8 = 0;
    }
    return g_9bd4f0;
}
/* file_getMesDataId 0x19C400, 208 bytes */
/* desc: Returns the message data file id from a three-column table according to the language setting. */
int file_getMesDataId(unsigned char i)
{
    switch (g_settings.b07) {
    case 0: return g_366090[i].b;
    case 1: return g_366090[i].a;
    case 2: return g_366090[i].c;
    case 3: case 4: case 5: case 6:
    default: return g_366090[i].a;
    }
}
