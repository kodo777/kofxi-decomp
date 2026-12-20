/* CRI ADX middleware (ADXF/PS2EE 7.44, ADXT/PS2EE 9.71, CVFS 2.53, SJ 6.36, ADXRT 3020; names from their error strings,
   config/port_libnames.tsv). The port reimplements the API, not the library: handles are host objects, its work areas in EE
   memory (the ADXT work buffers, the partition buffer) are left untouched, and the boot-state comparison masks them
   (docs/PORT.md). Files: ADXF partitions are AFS archives on the disc, read synchronously. Sound: M0 is silent; the players
   accept every call. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ps2rt.h"

static char root[64] = "";   /* the cvFs DVD root directory (file_initFileSystem: "data") */

/* ADXPS2 DVD device setup (0x1B8198, cvFsAddDev inside): the argument's first word is the root directory name */
void FUN_001b8198(unsigned int *prm)
{
    snprintf(root, sizeof root, "%s", (const char *)prm[0]);
    port_log("cri: dvd root \\%s", root);
}
void FUN_001b8298(void *flist) { (void)flist; }   /* DVCI file list (zdx\0flistht.dir): the port finds files in the ISO directly */
void FUN_001b3670(int a) { (void)a; }             /* ADXM thread setup (unconfirmed name); called by file and sound init */
void FUN_001b48c8(int a, int b) { (void)a; (void)b; }   /* ADX setup, (2, 14) at boot (unconfirmed) */
void FUN_001b1d28(void) {}                        /* ADXT_Init */
void FUN_001b85c8(int a) { (void)a; }             /* ADXPS2 setup (unconfirmed) */
void FUN_001b3658(void *cb, void *obj) { (void)cb; (void)obj; }   /* ADX error callback entry (snd_adxErrorCallback) */
void FUN_001b3fa8(void) {}                        /* ADXM server: main thread step */
void FUN_001b40f0(void) {}                        /* ADXM server: second step (unconfirmed) */
void FUN_001b3f90(int a) { (void)a; }             /* ADXM vsync step (the vsync callbacks call it) */

/* ADXF partitions */
enum { ADXF_STAT_STOP = 1, ADXF_STAT_READING, ADXF_STAT_READEND, ADXF_STAT_ERROR };
#define NPT 8
static struct { unsigned int lsn, nfiles, *ofs; int stat; } pt[NPT];

/* ADXF_LoadPartitionNw(ptid, fname, ptinfo, buf) (0x1AEF20): fname under the root; reads the AFS table at once */
int FUN_001aef20(int ptid, const char *fname, void *ptinfo, void *buf)
{
    char path[160]; unsigned int lsn, size, hdr[512], n, i;
    (void)ptinfo; (void)buf;
    if (ptid < 0 || ptid >= NPT) { port_log("cri: partition id %d out of range", ptid); exit(3); }
    snprintf(path, sizeof path, "\\%s%s%s", root, fname[0] == '\\' ? "" : "\\", fname);
    if (!port_disc_find(path, &lsn, &size) || !port_disc_read(lsn, 1, hdr) || memcmp(hdr, "AFS", 4)) {
        port_log("cri: partition %d: %s not found or not AFS", ptid, path); pt[ptid].stat = ADXF_STAT_ERROR; return 0;
    }
    n = hdr[1];
    free(pt[ptid].ofs);
    pt[ptid].ofs = malloc((size_t)n * 8 + 4096);
    if (!port_disc_read(lsn, (n * 8 + 8 + 2047) / 2048, pt[ptid].ofs)) { pt[ptid].stat = ADXF_STAT_ERROR; return 0; }
    memmove(pt[ptid].ofs, pt[ptid].ofs + 2, (size_t)n * 8);
    for (i = 0; i < n; i++)
        if (pt[ptid].ofs[2 * i] & 2047) { port_log("cri: %s file %u not sector aligned", path, i); exit(3); }
    pt[ptid].lsn = lsn; pt[ptid].nfiles = n; pt[ptid].stat = ADXF_STAT_READEND;
    port_log("cri: partition %d = %s (lsn %u, %u files)", ptid, path, lsn, n);
    return 0;
}
int FUN_001af940(int ptid) { return ptid >= 0 && ptid < NPT ? pt[ptid].stat : ADXF_STAT_ERROR; }   /* ADXF_GetPtStat */

/* ADXF handles: one file of a partition, read in whole sectors */
typedef struct { int used, stat; unsigned int lsn, nsct, pos, nread; } Adxf;
static Adxf adxf[16];

/* ADXF_OpenAfs(ptid, flid) (0x1B0348) */
Adxf *FUN_001b0348(int ptid, int flid)
{
    int i;
    if (ptid < 0 || ptid >= NPT || pt[ptid].stat != ADXF_STAT_READEND || flid < 0 || (unsigned)flid >= pt[ptid].nfiles) {
        port_log("cri: ADXF_OpenAfs(%d, %d): no such file", ptid, flid); exit(3);
    }
    for (i = 0; i < 16 && adxf[i].used; i++) {}
    if (i == 16) { port_log("cri: out of ADXF handles"); exit(3); }
    adxf[i].used = 1; adxf[i].stat = ADXF_STAT_STOP; adxf[i].pos = 0; adxf[i].nread = 0;
    adxf[i].lsn = pt[ptid].lsn + pt[ptid].ofs[2 * flid] / 2048;
    adxf[i].nsct = (pt[ptid].ofs[2 * flid + 1] + 2047) / 2048;
    return &adxf[i];
}
void FUN_001b04a0(Adxf *h) { if (h) h->used = 0; }                          /* ADXF_Close */
int FUN_001b1048(Adxf *h) { return (int)h->nsct; }                           /* ADXF_GetFsizeSct */
int FUN_001b12c0(Adxf *h) { return (int)h->nread; }                          /* ADXF_GetNumReadSct */
int FUN_001b1328(Adxf *h) { return h->stat; }                                /* ADXF_GetStat */
/* ADXF_ReadNw(h, nsct, buf) (0x1B0A60): starts a read of nsct sectors at the file position; returns the sectors requested
   (clipped to the file). Synchronous here: the status is READEND at once. */
int FUN_001b0a60(Adxf *h, int nsct, unsigned int buf)
{
    unsigned int n = (unsigned)nsct;
    if (buf & 63) { port_log("cri: ADXF_ReadNw buffer 0x%X not 64-byte aligned", buf); exit(3); }
    if (n > h->nsct - h->pos) n = h->nsct - h->pos;
    if (!port_disc_read(h->lsn + h->pos, n, (void *)buf)) { h->stat = ADXF_STAT_ERROR; return 0; }
    h->pos += n; h->nread = n; h->stat = ADXF_STAT_READEND;
    return (int)n;
}

/* ADXT players: silent. The handle is a host object; the work buffer in EE memory is not touched. */
typedef struct { int maxch; unsigned int work; int stat; int vol; } Adxt;
static Adxt adxt[32]; static int nadxt;
void FUN_001b7f40(int a) { (void)a; }   /* ADXT setting, (-1) at boot (unconfirmed) */
Adxt *FUN_001b87b8(int maxch, unsigned int work, int worksize)   /* ADXT_Create */
{
    (void)worksize;
    if (nadxt == 32) { port_log("cri: out of ADXT handles"); exit(3); }
    adxt[nadxt].maxch = maxch; adxt[nadxt].work = work; adxt[nadxt].stat = 0; adxt[nadxt].vol = 0;
    return &adxt[nadxt++];
}
void FUN_001b9d68(Adxt *h, int ch, int pan) { (void)h; (void)ch; (void)pan; }   /* ADXT_SetOutPan */
void FUN_001ba638(Adxt *h, int nsct) { (void)h; (void)nsct; }                   /* ADXT_SetReloadSct */
void FUN_001ba088(Adxt *h, int vol) { if (h) h->vol = vol; }                     /* ADXT_SetOutVol (kept for ADXT_GetOutVol) */
int FUN_001ba138(Adxt *h) { return h ? (short)h->vol : 0; }                      /* ADXT_GetOutVol: lh of the volume; 0 for a null handle */
void FUN_001b4a30(Adxt *h, int on) { (void)h; (void)on; }                       /* ADXT_SetLpFlg (CONFIRM name): 0/1 loop flag of the handle's stream */
/* playback (names from the error strings). Silent: a start ends at once (ADXT_STAT_PLAYEND 5), a stop returns to STOP (0) */
#define ADXT_STAT_STOP 0
#define ADXT_STAT_PLAYEND 5
void FUN_001b9280(Adxt *h) { if (h) h->stat = ADXT_STAT_STOP; }                                      /* ADXT_Stop */
void FUN_001bb010(Adxt *h, int on) { (void)h; (void)on; }                                            /* ADXT_Pause */
void FUN_001bc260(Adxt *h, void *afs, int idx) { (void)afs; (void)idx; if (h) h->stat = ADXT_STAT_PLAYEND; }   /* ADXT_StartMemIdx */
void FUN_001bc0e0(Adxt *h, void *data) { (void)data; if (h) h->stat = ADXT_STAT_PLAYEND; }          /* ADXT_StartMem2 */
void FUN_001bbe20(Adxt *h, int patid, int fid) { (void)patid; (void)fid; if (h) h->stat = ADXT_STAT_PLAYEND; }   /* ADXT_StartAfs (stops, then starts file fid of partition patid) */
int FUN_001b9370(Adxt *h) { return h ? h->stat : -1; }                                              /* ADXT_GetStat: -1 for a null handle as the original */
void FUN_001b1eb8(void) { nadxt = 0; }                                                               /* ADXT_Finish (CONFIRM name; 'ADXT handle is still active'): only snd_shutdown calls it */

/* ADXT_SetOutputMono(flag) (0x1BBB70; CONFIRM the name, the code walks every ADXT handle through adxt_Get/SetOutPan and
   adxt_Get/SetOutBalance): mono or stereo output from the sound options. The port's players are silent. */
void FUN_001bbb70(int mono) { (void)mono; }
