/* Real-hardware float harness, PS2 side (docs/PORT.md 'Real-hardware float test harness'; built by scripts/hwfloat/build.sh).
 *
 * It does no float maths of its own: it copies the game ranges of game.bin to their original addresses and the stubs of
 * cases.bin to STUB_BASE, then for every case copies its input block to IN_BASE, fills OUT_BASE with 0xCD, calls the stub
 * (a0 = IN_BASE, a1 = OUT_BASE) and appends the output block to the result. ee.py (compare.py) runs the same bytes.
 *
 * Result (RESULT_BASE, also written to mass:/ only: never to a memory card, slot 1 being the FMCB card): header 'KXHR', version, case count, the cases.bin hash (game sha1
 * prefix + case-list hash), model, ROMVER, then per case: id, out_len, out bytes (padded to 16).
 * Mailbox (MAILBOX), words: [0] magic 'KXHM', [1] state (1 running, 2 cases done, 3 file written, 4 no file (USB failed, or the emulator build), 5 bad case),
 * [2] unused, [3] result length, [4] cases done, [5] length of the screen log at LOG_BASE. The emulator build (-DNO_FILE_OUTPUT, hwfloat-pcsx2.elf) writes no file at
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
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <delaythread.h>
#include <stdarg.h>
#include <smod.h>
#include <smem.h>

#ifndef FILE_TAG
#define FILE_TAG ""          /* the suite's file name tag: "" (v2), "table_" (the float table, build.sh --suite table) */
#endif
#ifndef MODEL
#define MODEL "SCPH-50000"
#endif
#define STUB_BASE   0x01800000u
#define IN_BASE     0x01810000u
#define OUT_BASE    0x01820000u
#define IO_MAX      0x10000u
#define LOG_BASE    0x01830000u   /* a copy of every screen line (log_len in mailbox word 5), for reading over PINE */
#define LOG_MAX     0x10000u
#define MAILBOX     0x018FFF00u
#define RESULT_BASE 0x01900000u
#define RESULT_MAX  0x00600000u

extern unsigned char cases_bin[], game_bin[];
extern unsigned int cases_bin_size, game_bin_size;
#define IRX(n) extern unsigned char n##_irx[]; extern unsigned int n##_irx_size;   /* build B only (blobs-b.o) */
IRX(iomanX) IRX(fileXio) IRX(usbd) IRX(bdm) IRX(bdmfs_fatfs) IRX(usbmass_bd)
#include <fileXio.h>   /* FILEXIO_IRX, the fileXio RPC server id */

/* USB build (build.sh makes both):
 *   A  no IOP reset, no module loading: writes through the drivers the launcher (wLaunchELF, which by default does not reset
 *      the IOP when it starts an ELF) left running, if they survived the launch;
 *   B  IOP reset, then wLaunchELF_ISR's own USB setup: its precompiled iomanX, fileXio, bdm, bdmfs_fatfs, usbmass_bd (its
 *      iop/__precompiled/, build/hwfloat/wle-irx/) and ps2sdk's usbd, loaded in its order (iomanX, fileXio; usbd, bdm,
 *      bdmfs_fatfs, usbmass_bd), all without arguments, then its delay(3) busy wait (~1 s) before the first access. */
#ifndef USB_MODE
#define USB_MODE 'A'   /* the default since the SCPH-50000 run of 2026-12-28, where A wrote the result */
#endif

static volatile unsigned int *const mb = (volatile unsigned int *)MAILBOX;
static unsigned char *const res = (unsigned char *)RESULT_BASE;
static unsigned int rlen;

/* screen output, also appended to the RAM log (LOG_BASE; length in mailbox word 5) */
static void say(const char *fmt, ...)
{
    static char buf[256];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    scr_printf("%s", buf);
    unsigned int n = strlen(buf), l = mb[5];
    if (l + n <= LOG_MAX) { memcpy((char *)LOG_BASE + l, buf, n); mb[5] = l + n; }
}

static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }
static void put(const void *p, unsigned int n) { memcpy(res + rlen, p, n); rlen += n; while (rlen & 15) res[rlen++] = 0; }

static int reset_tries, sync_tries;
__attribute__((unused)) static void iop_reset(void)
{
    SifInitRpc(0);
    while (!SifIopReset("", 0)) reset_tries++;
    while (!SifIopSync()) sync_tries++;
    SifInitRpc(0);
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();
}

/* the IOP's resident modules, read from IOP RAM (smod): shows whether anything of the launcher (uLaunchELF's USB drivers)
 * survived the reset, and whether ours stayed resident */
static void iop_modules(const char *when)
{
    smod_mod_info_t m, *cur = NULL; char name[40]; int n = 0;
    say("IOP modules %s:", when);
    while (n < 64 && smod_get_next_mod(cur, &m)) {
        memset(name, 0, sizeof name);
        if (m.name) smem_read(m.name, name, sizeof name - 8);
        name[sizeof name - 1] = 0;
        say(" %s", name[0] ? name : "?");
        static smod_mod_info_t keep; keep = m; cur = &keep; n++;
    }
    say(" (%d)\n", n);
}

static void romver(char *out)
{
    int fd = fioOpen("rom0:ROMVER", FIO_O_RDONLY);
    memset(out, 0, 16);
    if (fd >= 0) { fioRead(fd, out, 15); fioClose(fd); }
    for (int i = 0; i < 16; i++) if (out[i] == '\n' || out[i] == '\r') out[i] = 0;
}

/* load an embedded IRX; prints the load id and the module's own start result (a module that fails its start returns
 * MODULE_NO_RESIDENT_END = 1 and is gone): both must be fine */
__attribute__((unused)) static int load(const char *name, unsigned char *p, unsigned int n)
{
    int r = -999, id = SifExecModuleBuffer(p, n, 0, NULL, &r);
    say("  %-12s id %d, start %d%s\n", name, id, r, id < 0 || r == 1 ? "  <- FAILED" : "");
    return id < 0 || r == 1 ? -1 : 0;
}

/* USB only (memory card slot 1 is the FMCB card: no memory-card code). The IOP was reset at start, so the harness brings its
 * own stack: iomanX, fileXio, then usbd, bdm, bdmfs_fatfs, usbmass_bd (the order of ps2_drivers' init_usb_driver). The stick enumerates
 * a few seconds after usbmass_bd starts: every 250 ms for up to 30 s try mass0: then mass: (Dopen of the root, for the screen,
 * and an open-for-create of the result file, which decides), then write in
 * 64 KB pieces. Every return code goes on screen. */
/* the BDM units the FAT driver has mounted, as the EE sees them: mass0: .. mass3: (Dopen of each root), and the stat of mass: */
static void device_list(void)
{
    char root[16]; iox_stat_t st;
    say("  devices:");
    for (int u = 0; u < 4; u++) {
        snprintf(root, sizeof root, "mass%d:/", u);
        int dd = fileXioDopen(root);
        say(" mass%d %s%d", u, dd >= 0 ? "OK fd " : "", dd);
        if (dd >= 0) fileXioDclose(dd);
    }
    memset(&st, 0, sizeof st);
    say("; getstat mass:/ %d\n", fileXioGetStat("mass:/", &st));
}

static int write_mass(char *where, unsigned int where_len)
{
    static const char *const dev[2] = {"mass0:", "mass:"};
    int ok = 0, i, t;
#if USB_MODE == 'A'
    /* no loading: is a fileXio RPC server there at all? (fileXioInit would wait for one for ever) */
    say("USB output: the launcher's drivers\n");
    SifRpcClientData_t cd; memset(&cd, 0, sizeof cd);
    for (t = 0; t < 30; t++) {                       /* 30 x 100 ms */
        int b = SifBindRpc(&cd, FILEXIO_IRX, 0);
        if (b < 0) { say("  SifBindRpc fileXio -> %d\n", b); return -1; }
        if (cd.server) break;
        DelayThread(100 * 1000);
    }
    if (!cd.server) { say("  no fileXio RPC server after 3 s: the launcher's drivers did not survive the ELF launch\n"); return -1; }
    say("  fileXio RPC server found after %d ms\n", t * 100);
    (void)ok;
#else
    say("USB output: loading wLaunchELF_ISR's modules\n");
    ok |= load("iomanX", iomanX_irx, iomanX_irx_size);
    ok |= load("fileXio", fileXio_irx, fileXio_irx_size);
    ok |= load("usbd", usbd_irx, usbd_irx_size);
    ok |= load("bdm", bdm_irx, bdm_irx_size);
    ok |= load("bdmfs_fatfs", bdmfs_fatfs_irx, bdmfs_fatfs_irx_size);
    ok |= load("usbmass_bd", usbmass_bd_irx, usbmass_bd_irx_size);
    if (ok) say("  a module failed to load or start (above); trying anyway\n");
    for (i = 0; i < 3; i++) { volatile int n = 0x01000000; while (n--) __asm__ volatile("nop\nnop\nnop\nnop"); }   /* wLE's delay(3) */
#endif
    t = fileXioInit();
    say("  fileXioInit %d\n", t);
    /* poll: each name, the root (Dopen) and the file itself (open for create: a driver whose root cannot be listed still counts) */
    int lastd[2] = {0, 0}, lasto[2] = {0, 0}, fd = -1;
    say("  waiting for the stick (up to 30 s) ");
    for (t = 0; t < 120 && fd < 0; t++) {            /* 120 x 250 ms */
        if (t && t % 4 == 0) say(".");
        for (i = 0; i < 2 && fd < 0; i++) {
            char root[16]; snprintf(root, sizeof root, "%s/", dev[i]);
            int dd = fileXioDopen(root);
            lastd[i] = dd;
            if (dd >= 0) fileXioDclose(dd);
            snprintf(where, where_len, "%s/hwfloat_" FILE_TAG "%s.bin", dev[i], MODEL);
            fd = fileXioOpen(where, FIO_O_WRONLY | FIO_O_CREAT | FIO_O_TRUNC, 0666);
            lasto[i] = fd;
        }
        if (fd < 0) DelayThread(250 * 1000);
    }
    say("\n");
    device_list();
    if (fd < 0) {
        iop_modules("after loading");
        say("  no USB file after 30 s: mass0: Dopen %d, open %d; mass: Dopen %d, open %d\n", lastd[0], lasto[0], lastd[1], lasto[1]);
        return -1;
    }
    say("  %s open after %d ms (fd %d)\n", where, (t - 1) * 250, fd);
    unsigned int off = 0; int w = 0;
    while (off < rlen) {
        unsigned int n = rlen - off > 0x10000 ? 0x10000 : rlen - off;
        w = fileXioWrite(fd, res + off, n);
        if (w != (int)n) { say("  write at %u: %d of %u\n", off, w, n); break; }
        off += n;
    }
    int c = fileXioClose(fd);
    if (off == rlen && c >= 0) return 0;
    say("  %u of %u bytes written, close -> %d\n", off, rlen, c);
    return -1;
}

int main(void)
{
    char rv[16];
    mb[5] = 0; mb[0] = 0x4D48584B; mb[1] = 1; mb[2] = 0; mb[3] = 0; mb[4] = 0;
    init_scr();
    say("kofxi hwfloat harness (" MODEL ")\n");
#if USB_MODE == 'A'
    say("build A: no IOP reset, no module loading (uses the launcher's USB drivers)\n");
    SifInitRpc(0);
    iop_modules("left by the launcher");
#else
    say("build B: IOP reset, then wLaunchELF_ISR's USB modules, order and delay\n");
    iop_reset();
    say("IOP reset: SifIopReset retries %d, SifIopSync waits %d\n", reset_tries, sync_tries);
    iop_modules("after reset");
#endif
    romver(rv);
    say("ROMVER %s\n", rv);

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
    say("%u cases\n", ncases);
    for (unsigned int i = 0; i < ncases; i++) {
        unsigned int id = rd32(p), entry = rd32(p + 4), inl = rd32(p + 8), outl = rd32(p + 12);
        const unsigned char *in = p + 48;
        if (inl > IO_MAX || outl > IO_MAX || rlen + 16 + outl > RESULT_MAX) { say("case %u: bad sizes\n", id); mb[1] = 5; for (;;) ; }
        memcpy((void *)IN_BASE, in, inl);
        memset((void *)OUT_BASE, 0xCD, outl);
        FlushCache(0);
        ((void (*)(void *, void *))entry)((void *)IN_BASE, (void *)OUT_BASE);
        unsigned int rec[4] = {id, outl, 0, 0};
        put(rec, 16); put((void *)OUT_BASE, outl);
        mb[4] = i + 1;
        if ((i & 7) == 7 || i + 1 == ncases) say("\r  %u / %u", i + 1, ncases);
        p += (48 + inl + 15) & ~15u;
    }
    mb[3] = rlen; mb[1] = 2;
    say("\ncases done, %u bytes\n", rlen);
    FlushCache(0);

#ifdef NO_FILE_OUTPUT
    say("emulator build: no file written (read over PINE)\n"); mb[1] = 4; for (;;) ;
#endif
    /* USB only: memory card slot 1 is the FMCB card on the target console, so nothing is ever written to a memory card */
    char where[64] = "mass:/hwfloat_" FILE_TAG MODEL ".bin";
    if (write_mass(where, sizeof where) == 0) { say("done: %s (%u bytes)\nYou can switch the console off.\n", where, rlen); mb[1] = 3; }
    else {
        say("\nFAILED: could not write the result to USB (codes above; last tried %s).\nNothing was written anywhere (no memory card is used).\n"
                   "Check the stick (FAT32, MBR, front USB port) and run the ELF again.\n", where);
        mb[1] = 4;
    }
    for (;;) ;
    return 0;
}
