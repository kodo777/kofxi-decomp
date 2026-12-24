/* The GS for the port (docs/PORT.md M1, docs/PORT-DESIGN.md section 6): GIF unpacker, GS registers, 4 MB local memory with the
   hardware's page/block/column layouts, host-to-local, local-to-local and local-to-host transfers, a CPU rasterizer and the display circuits.
   Written from the GS manual's rules; PCSX2's software renderer is the behaviour reference only (no code or tables from it). */
#ifndef PORT_GS_H
#define PORT_GS_H
typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

void gs_gif(u32 addr, u32 qwc);             /* a PATH3 transfer of qwc qwords from the arena (GIF DMA channel 2) */
u32 gs_read(void *dst, u32 n);             /* local to host (TRXDIR 1): the next n bytes of pixel data; returns the bytes read */
void gs_priv_write(u32 reg, u64 v);         /* a privileged register (0x12000000 + reg): PMODE, SMODE2, DISPFB1/2, ... */
u64 gs_priv_read(u32 reg);
u32 *gs_vram(void);                         /* 4 MB local memory, in GS address order (block/column layout applied by the GS) */
void gs_vsync(void);                        /* one vsync: the display circuits' output is ready (PNG dumps) */
int gs_display(u32 *rgba, int *w, int *h);  /* the merged display output, 32-bit RGBA, at most 1024x1024; 0 if nothing shown */
int gs_png_write(const char *path, const u32 *rgba, int w, int h);
void gs_png_at(unsigned frame, const char *path);   /* --png N OUT: write the display at sceGsSyncV call N */
void gs_report(void);                       /* end-of-run statistics (primitive and register counts, unsupported features) */
#include <stddef.h>
size_t gs_state_size(void);                 /* the whole GS state as bytes (PORT_GSREC's state.bin, gsreplay's replay start) */
void gs_state_save(void *buf);
void gs_state_load(const void *buf);
#endif
