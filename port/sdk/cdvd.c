/* libcdvd on the host: reads are synchronous 2048-byte sector reads from the ISO (the game addresses files by LSN through
   its own disc table g_366de0, which matches the image: all 920 entries checked 2026-12-19). Return values as libcdvd
   defines them: sceCdSync 0 = done, sceCdDiskReady 2 = ready (6 = not ready), sceCdGetError 0 = none, 1 = aborted. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ps2rt.h"

static int cd_err;

int FUN_0011bc88(int mode) { (void)mode; return 1; }                  /* sceCdInit */
int FUN_0011c918(int media) { (void)media; return 1; }                /* sceCdMmode (DVD) */
int FUN_0011c188(int mode) { (void)mode; return 2; }                  /* sceCdDiskReady */
int FUN_0011b970(int mode) { (void)mode; return 0; }                  /* sceCdSync: every read has completed */
int FUN_0011c658(void) { return cd_err; }                             /* sceCdGetError */
int FUN_0011c7a8(void) { cd_err = 1; return 1; }                      /* sceCdBreak: nothing runs, the next GetError says aborted */

/* sceCdRead(lsn, nsect, buf, mode): 1 = accepted. A read past the image is a disc error (GetError 0x30, SCECdErREAD) */
int FUN_0011c3a8(unsigned int lsn, unsigned int nsect, unsigned int buf, void *mode)
{
    (void)mode;
    if (!port_disc_read(lsn, nsect, (void *)buf)) { port_log("cd read error: lsn %u, %u sectors", lsn, nsect); cd_err = 0x30; return 1; }
    cd_err = 0;
    return 1;
}

/* sceCdReadClock(clock): stat, second, minute, hour, pad, day, month, year in BCD (the PS2 keeps local time; this disc is
   Japanese). sys_main seeds rand from it, so it decides every random choice of a run: it is pinned by default to
   2006-07-27 12:00:00 (docs/PORT.md 'Determinism': identical inputs give identical runs). PORT_CLOCK=YYYY-MM-DDTHH:MM:SS
   pins another time (the capture comparison), PORT_CLOCK=now takes the host's local time. */
static unsigned char bcd(int v) { return (unsigned char)((v / 10) << 4 | v % 10); }
int FUN_0011ca10(unsigned char *c)
{
    struct tm tm; time_t now = time(0);
    const char *pin = getenv("PORT_CLOCK");
    if (!pin) pin = "2006-07-27T12:00:00";
    localtime_r(&now, &tm);
    if (strcmp(pin, "now")) {
        memset(&tm, 0, sizeof tm);
        if (sscanf(pin, "%d-%d-%dT%d:%d:%d", &tm.tm_year, &tm.tm_mon, &tm.tm_mday, &tm.tm_hour, &tm.tm_min, &tm.tm_sec) != 6) {
            fprintf(stderr, "port: PORT_CLOCK must be YYYY-MM-DDTHH:MM:SS\n"); exit(2);
        }
        tm.tm_year -= 1900; tm.tm_mon -= 1;
    }
    c[0] = 0; c[1] = bcd(tm.tm_sec); c[2] = bcd(tm.tm_min); c[3] = bcd(tm.tm_hour);
    c[4] = 0; c[5] = bcd(tm.tm_mday); c[6] = bcd(tm.tm_mon + 1); c[7] = bcd(tm.tm_year % 100);
    return 1;
}
