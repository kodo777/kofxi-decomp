/* Real-hardware float harness, PS2 side (docs/PORT.md 'Real-hardware float test harness'; built by scripts/hwfloat/build.sh).
 *
 * It does no float maths of its own: it copies the game ranges of game.bin to their original addresses and the stubs of
 * cases.bin to STUB_BASE, then for every case copies its input block to IN_BASE, fills OUT_BASE with 0xCD, calls the stub
 * (a0 = IN_BASE, a1 = OUT_BASE) and appends the output block to the result. ee.py (compare.py) runs the same bytes.
 *
 * Result (RESULT_BASE, also written to mass:/ or mc0:/): header 'KXHR', version, case count, the cases.bin hash (game sha1
 * prefix + case-list hash), model, ROMVER, then per case: id, out_len, out bytes (padded to 16).
 * Mailbox (MAILBOX), words: [0] magic 'KXHM', [1] state (1 running, 2 cases done, 3 file written, 4 no file, 5 bad case),
 * [2] unused, [3] result length, [4] cases done. The emulator build (-DNO_FILE_OUTPUT, hwfloat-pcsx2.elf) writes no file at
 * all: scripts/hwfloat/pcsx2run.py reads the result over PINE, and nothing can reach the emulator's memory card.
 */
#define NEWLIB_PORT_AWARE   /* fio/fileXio called directly; no newlib file I/O in this program */
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <iopcontrol.h>
#include <sbv_patches.h>
#include <debug.h>
#include <fileio.h>
#include <fileXio_rpc.h>
#include <libmc.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#ifndef MODEL
#define MODEL "SCPH-50000"
#endif
#define STUB_BASE   0x01800000u
#define IN_BASE     0x01810000u
#define OUT_BASE    0x01820000u
#define IO_MAX      0x10000u
#define MAILBOX     0x018FFF00u
#define RESULT_BASE 0x01900000u
#define RESULT_MAX  0x00600000u

extern unsigned char cases_bin[], game_bin[];
extern unsigned int cases_bin_size, game_bin_size;
#define IRX(n) extern unsigned char n##_irx[]; extern unsigned int n##_irx_size;
IRX(iomanX) IRX(fileXio) IRX(usbd) IRX(bdm) IRX(bdmfs_fatfs) IRX(usbmass_bd)

static volatile unsigned int *const mb = (volatile unsigned int *)MAILBOX;
static unsigned char *const res = (unsigned char *)RESULT_BASE;
static unsigned int rlen;

static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }
static void put(const void *p, unsigned int n) { memcpy(res + rlen, p, n); rlen += n; while (rlen & 15) res[rlen++] = 0; }

static void iop_reset(void)
{
    SifInitRpc(0);
    while (!SifIopReset("", 0)) ;
    while (!SifIopSync()) ;
    SifInitRpc(0);
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();
}

static void romver(char *out)
{
    int fd = fioOpen("rom0:ROMVER", FIO_O_RDONLY);
    memset(out, 0, 16);
    if (fd >= 0) { fioRead(fd, out, 15); fioClose(fd); }
    for (int i = 0; i < 16; i++) if (out[i] == '\n' || out[i] == '\r') out[i] = 0;
}

static int load(const char *name, unsigned char *p, unsigned int n)
{
    int r = 0, id = SifExecModuleBuffer(p, n, 0, NULL, &r);
    if (id < 0) scr_printf("  module %s: error %d\n", name, id);
    return id;
}

static int write_mass(const char *path)
{
    int fd = -1;
    if (load("iomanX", iomanX_irx, iomanX_irx_size) < 0 || load("fileXio", fileXio_irx, fileXio_irx_size) < 0) return -1;
    load("usbd", usbd_irx, usbd_irx_size); load("bdm", bdm_irx, bdm_irx_size);
    load("bdmfs_fatfs", bdmfs_fatfs_irx, bdmfs_fatfs_irx_size); load("usbmass_bd", usbmass_bd_irx, usbmass_bd_irx_size);
    fileXioInit();
    for (int t = 0; t < 10 && fd < 0; t++) {          /* the stick needs a few seconds to show up */
        sleep(1);
        fd = fileXioOpen(path, FIO_O_WRONLY | FIO_O_CREAT | FIO_O_TRUNC, 0666);
    }
    if (fd < 0) return -1;
    int w = fileXioWrite(fd, res, rlen);
    fileXioClose(fd);
    return w == (int)rlen ? 0 : -1;
}

static int write_mc(const char *name)
{
    int fd, r;
    if (SifLoadModule("rom0:XSIO2MAN", 0, NULL) < 0 || SifLoadModule("rom0:XMCMAN", 0, NULL) < 0 || SifLoadModule("rom0:XMCSERV", 0, NULL) < 0) return -1;
    if (mcInit(MC_TYPE_XMC) < 0) return -1;
    int type = 0, free = 0, format = 0;
    mcGetInfo(0, 0, &type, &free, &format); mcSync(0, NULL, &r);
    scr_printf("  memory card 1: type %d, %d KB free\n", type, free);
    if (free >= 0 && free < (int)(rlen / 1024) + 64) { scr_printf("  not enough space (need %u KB)\n", rlen / 1024 + 64); return -1; }
    mcMkDir(0, 0, "HWFLOAT"); mcSync(0, NULL, &r);
    mcOpen(0, 0, name, 0x0200 | 0x0002); mcSync(0, NULL, &fd);      /* create, write */
    if (fd < 0) return -1;
    mcWrite(fd, res, rlen); mcSync(0, NULL, &r);
    mcClose(fd); mcSync(0, NULL, NULL);
    return r == (int)rlen ? 0 : -1;
}

int main(void)
{
    char rv[16];
    init_scr();
    scr_printf("kofxi hwfloat harness (" MODEL ")\n");
    mb[0] = 0x4D48584B; mb[1] = 1; mb[2] = 0; mb[3] = 0; mb[4] = 0;
    iop_reset();
    romver(rv);
    scr_printf("ROMVER %s\n", rv);

    /* game ranges and stubs */
    const unsigned char *g = game_bin + 8;
    for (unsigned int i = 0, n = rd32(game_bin + 4); i < n; i++) {
        unsigned int a = rd32(g), len = rd32(g + 4);
        memcpy((void *)a, g + 8, len); g += 8 + len;
    }
    const unsigned char *c = cases_bin;
    unsigned int ncases = rd32(c + 8), stubsz = rd32(c + 12), hdr = 32;
    memcpy((void *)STUB_BASE, c + hdr, stubsz);
    FlushCache(0); FlushCache(2);

    /* result header, 64 bytes: magic, version 1, cases.bin version and count, its hashes, model, ROMVER */
    unsigned char h[64] = {0};
    memcpy(h, "KXHR", 4); h[4] = 1; memcpy(h + 8, c + 4, 8); memcpy(h + 16, c + 16, 16);
    strncpy((char *)h + 32, MODEL, 15); memcpy(h + 48, rv, 16);
    rlen = 0; put(h, 64);

    const unsigned char *p = c + hdr + ((stubsz + 15) & ~15u);
    scr_printf("%u cases\n", ncases);
    for (unsigned int i = 0; i < ncases; i++) {
        unsigned int id = rd32(p), entry = rd32(p + 4), inl = rd32(p + 8), outl = rd32(p + 12);
        const unsigned char *in = p + 48;
        if (inl > IO_MAX || outl > IO_MAX || rlen + 16 + outl > RESULT_MAX) { scr_printf("case %u: bad sizes\n", id); mb[1] = 5; for (;;) ; }
        memcpy((void *)IN_BASE, in, inl);
        memset((void *)OUT_BASE, 0xCD, outl);
        FlushCache(0);
        ((void (*)(void *, void *))entry)((void *)IN_BASE, (void *)OUT_BASE);
        unsigned int rec[4] = {id, outl, 0, 0};
        put(rec, 16); put((void *)OUT_BASE, outl);
        mb[4] = i + 1;
        if ((i & 7) == 7 || i + 1 == ncases) scr_printf("\r  %u / %u", i + 1, ncases);
        p += (48 + inl + 15) & ~15u;
    }
    mb[3] = rlen; mb[1] = 2;
    scr_printf("\ncases done, %u bytes\n", rlen);
    FlushCache(0);

#ifdef NO_FILE_OUTPUT
    scr_printf("emulator build: no file written (read over PINE)\n"); mb[1] = 4; for (;;) ;
#endif
    const char *where = "mass:/hwfloat_" MODEL ".bin";
    int ok = write_mass(where);
    if (ok < 0) { where = "mc0:/HWFLOAT/hwfloat_" MODEL ".bin"; scr_printf("USB failed, trying the memory card\n"); ok = write_mc("HWFLOAT/hwfloat_" MODEL ".bin"); }
    if (ok == 0) { scr_printf("done: %s (%u bytes)\nYou can switch the console off.\n", where, rlen); mb[1] = 3; }
    else { scr_printf("FAILED to write the result (USB and memory card)\n"); mb[1] = 4; }
    for (;;) ;
    return 0;
}
