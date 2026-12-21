/* ps2rt: shared declarations of the port runtime and platform layer (docs/PORT.md) */
#ifndef PS2RT_H
#define PS2RT_H
#define PORT_ELF_SHA1 "5b40279f5de311847c5df352022dbb045d3ddd9c"   /* orig/SLPS_256.60, VER 1.03 */
#define PORT_ISO_SHA1 "5df730fae1e8f13294cd497f2b0939497038033e"   /* the user's disc image (docs/PORT-DESIGN.md section 12) */
extern unsigned int port_frames, port_max_frames;
void port_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
const char *port_mips_name(unsigned int addr, unsigned int *start);
void port_stub(unsigned int mips, const char *name, void *caller) __attribute__((noreturn));
void port_report(void);   /* the end-of-run report: frames, GIF traffic, stubs reached */
extern unsigned int port_dump_at; extern const char *port_dump_out;   /* --dump-at N OUT */
void port_dump_arena(const char *path);                                /* the arena, snapshot layout */
int port_pad_script(const char *spec);   /* --pad (port/sdk/pad.c) */
void port_frame(void);    /* one vsync: counts the frame, runs the vsync callback, stops at --frames */
int sha1_file(const char *path, char hex[41]);
void port_platform_init(const char *iso);
void port_gs_crt(int inter, int omode, int ffmode);   /* the display mode (SetGsCrt) */
int port_disc_read(unsigned int lsn, unsigned int nsect, void *buf);   /* 2048-byte sectors from the ISO; 0 = past its end */
int port_disc_find(const char *path, unsigned int *lsn, unsigned int *size);   /* ISO9660 path lookup */
void port_gif_send(unsigned int addr, unsigned int qwc);   /* a GIF transfer (normal mode): M1 interprets it */
/* --window (port/platform/window.c, SDL3) */
void port_window_open(int scale);
void port_window_frame(void);
int port_window_on(void);
void port_window_nopace(void);
void port_window_shot_at(unsigned frame, const char *path);
int port_key_script(const char *spec);
unsigned short port_input_buttons(void);   /* held buttons, libpad bit order, 1 = held */
int port_input_sticks(unsigned char out[4]);   /* DualShock analog bytes (right X/Y, left X/Y); 0 = no gamepad */
#endif
