/* ps2rt: shared declarations of the port runtime and platform layer (docs/PORT.md) */
#ifndef PS2RT_H
#define PS2RT_H
#define PORT_ELF_SHA1 "5b40279f5de311847c5df352022dbb045d3ddd9c"   /* orig/SLPS_256.60, VER 1.03 */
#define PORT_ISO_SHA1 "5df730fae1e8f13294cd497f2b0939497038033e"   /* the user's disc image (docs/PORT-DESIGN.md section 12) */
extern unsigned int port_frames, port_max_frames;
void port_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
const char *port_mips_name(unsigned int addr, unsigned int *start);
void port_stub(unsigned int mips, const char *name, void *caller) __attribute__((noreturn));
int sha1_file(const char *path, char hex[41]);
void port_platform_init(const char *iso);
void port_gs_crt(int inter, int omode, int ffmode);   /* the display mode (SetGsCrt) */
void port_gif_send(unsigned int addr, unsigned int qwc);   /* a GIF transfer (normal mode): M1 interprets it */
#endif
