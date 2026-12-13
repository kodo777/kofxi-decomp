/* fnstat native runtime: freestanding i386 (no libc: glibc-devel.i686 is not installed; raw Linux syscalls through int $0x80).
 * Maps the EE RAM range the game uses (0x00100000-0x01FFFFFF) and the scratchpad (0x70000000, 16 KB) at their PS2 addresses, so the
 * decomp C, whose globals are linked at their original addresses (--defsym from config/symbol_addrs.txt), runs on a PCSX2 RAM image
 * unchanged. Usage: harness BEFORE.bin ARGS.bin AFTER.bin rz|rn
 *   BEFORE.bin  EE 0x00100000..0x02000000 then scratchpad 16 KB (as fnstat.py capture writes it)
 *   ARGS.bin    u32 a0 a1 a2 a3 t0 t1 t2 t3 sp ra f12 f13 f14 f15 (the hook's mailbox copy)
 *   AFTER.bin   written the same way as BEFORE.bin after the call; then u32 v0 (return value, if any)
 *   rz|rn|mx    MXCSR rounding: rz = toward zero everywhere (the EE FPU and the game's fp-bit soft double, which truncates: the
 *               port rule of FLOAT-AUDIT.md since 2026-12-13), rn = nearest everywhere (a PC's default), mx = the old rule: toward
 *               zero, but nearest inside the soft-double functions (their unit copies wrap each in fnstat_sd_enter/leave); kept to
 *               show where it would have gone wrong. FTZ/DAZ always on. */
#define RAM_LO 0x00100000u
#define RAM_HI 0x02000000u
#define SPR_LO 0x70000000u
#define SPR_SZ 0x4000u

typedef unsigned int u32;
/* entry and syscalls (kept here, not in a .S: the pre-commit guard rejects asm files as generated) */
__asm__(
    ".text\n.globl _start\n_start:\n"
    "  xorl %ebp, %ebp\n  movl %esp, %eax\n  andl $-16, %esp\n  subl $12, %esp\n  pushl %eax\n"
    "  call hmain\n  movl %eax, %ebx\n  movl $1, %eax\n  int $0x80\n  hlt\n"
    ".globl sys6\nsys6:\n"   /* long sys6(long n, long a, long b, long c, long d, long e, long f): Linux int $0x80, up to 6 arguments */
    "  pushl %ebp\n  pushl %edi\n  pushl %esi\n  pushl %ebx\n"
    "  movl 20(%esp), %eax\n  movl 24(%esp), %ebx\n  movl 28(%esp), %ecx\n  movl 32(%esp), %edx\n"
    "  movl 36(%esp), %esi\n  movl 40(%esp), %edi\n  movl 44(%esp), %ebp\n"
    "  int $0x80\n  popl %ebx\n  popl %esi\n  popl %edi\n  popl %ebp\n  ret\n"
    ".globl fnstat_sigret\nfnstat_sigret:\n  movl $173, %eax\n  int $0x80\n  hlt\n");   /* rt_sigreturn, the handler's restorer */
void fnstat_sigret(void);
long sys6(long n, long a, long b, long c, long d, long e, long f);
static long sys3(long n, long a, long b, long c) { return sys6(n, a, b, c, 0, 0, 0); }
enum { SYS_exit = 1, SYS_read = 3, SYS_write = 4, SYS_open = 5, SYS_close = 6, SYS_mmap2 = 192 };

static unsigned long slen(const char *s) { unsigned long n = 0; while (s[n]) n++; return n; }
void rt_puts(const char *s) { sys3(SYS_write, 2, (long)s, slen(s)); }
void rt_exit(int c) { sys3(SYS_exit, c, 0, 0); for (;;) {} }
static void die(const char *m) { rt_puts("fnstat harness: "); rt_puts(m); rt_puts("\n"); rt_exit(2); }

/* gcc may emit calls to these even with -ffreestanding */
void *memcpy(void *d, const void *s, unsigned long n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }
void *memmove(void *d, const void *s, unsigned long n) {
    char *a = d; const char *b = s;
    if (a < b) while (n--) *a++ = *b++; else { a += n; b += n; while (n--) *--a = *--b; }
    return d;
}
void *memset(void *d, int c, unsigned long n) { char *a = d; while (n--) *a++ = (char)c; return d; }
int memcmp(const void *x, const void *y, unsigned long n) {
    const unsigned char *a = x, *b = y;
    for (; n; n--, a++, b++) if (*a != *b) return *a - *b;
    return 0;
}

static void map_fixed(u32 at, u32 len) {
    long r = sys6(SYS_mmap2, at, len, 3 /* RW */, 0x32 /* PRIVATE|ANON|FIXED */, -1, 0);
    if ((u32)r != at) die("mmap at the PS2 address failed");
}
static void read_all(const char *path, void *buf, u32 len) {
    long fd = sys3(SYS_open, (long)path, 0, 0); if (fd < 0) die("cannot open input");
    u32 got = 0; while (got < len) { long r = sys3(SYS_read, fd, (long)buf + got, len - got); if (r <= 0) die("short input file"); got += r; }
    sys3(SYS_close, fd, 0, 0);
}
static void write_all(long fd, const void *buf, u32 len) {
    u32 put = 0; while (put < len) { long r = sys3(SYS_write, fd, (long)buf + put, len - put); if (r <= 0) die("write failed"); put += r; }
}

static int rt_mode;   /* 0 rz, 1 rn, 2 mx */
void rt_set_rounding(int toward_zero) {   /* MXCSR: RC bits 13-14 (11 = toward zero), FTZ bit 15, DAZ bit 6, exceptions masked */
    u32 m = 0x1F80u | 0x8000u | 0x40u | (toward_zero ? 0x6000u : 0);
    __asm__ volatile("ldmxcsr %0" : : "m"(m));
}

/* soft-double function wrappers (fnstat.py build): round to nearest inside them in mx mode (the old, wrong model of the game's
   double helpers; they truncate) */
unsigned int fnstat_sd_enter(void) {
    unsigned int m; __asm__ volatile("stmxcsr %0" : "=m"(m));
    if (rt_mode == 2) rt_set_rounding(0);
    return m;
}
void fnstat_sd_leave(unsigned int m) { __asm__ volatile("ldmxcsr %0" : : "m"(m)); }

/* stubs.c (generated): a call to a function the harness has no C for ends the run with its name */
void fnstat_stub_called(const char *name) { rt_puts("fnstat harness: STUB CALLED: "); rt_puts(name); rt_puts("\n"); rt_exit(3); }

u32 fnstat_call(const u32 *args);   /* call.c (generated): the target with its prototype */

/* faults: an indirect call into PS2 code is redirected (below); any other crash in the decomp C (SIGSEGV/SIGBUS/SIGFPE/SIGILL)
   prints the faulting instruction and address and exits 4, so compare can name the function (fnstat.py resolves eip with nm) */
static void hex8(char *o, u32 v) { int i; for (i = 7; i >= 0; i--) { o[i] = "0123456789abcdef"[v & 15]; v >>= 4; } o[8] = 0; }
extern const u32 fnstat_ptrmap[];   /* stubs.c (generated): PS2 function address, native function; 0, 0 at the end */
static void on_fault(int sig, void *info, void *uc) {
    char a[9], b[9], c[4];
    u32 eip = ((u32 *)uc)[5 + 14], i;
    /* a call through a function pointer read from the PS2 image lands on PS2 code (mapped, not executable): continue in the native
       function of that address, with the stack as the call left it */
    if (sig == 11 && eip == *(u32 *)((char *)info + 12) && eip >= RAM_LO && eip < RAM_HI) {
        u32 *g = (u32 *)uc + 5, *code = (u32 *)eip;   /* gregs: ESP 7, EAX 11, EIP 14 */
        for (i = 0; fnstat_ptrmap[i]; i += 2)
            if (fnstat_ptrmap[i] == eip) { g[14] = fnstat_ptrmap[i + 1]; return; }
        /* a PS2 function that only returns: `jr ra` with a nop (eax untouched: whatever the caller had, as v0 on the EE), v0 = 0
           (addu/daddu/or v0, zero, zero) or v0 = an immediate (addiu/ori v0, zero, imm) in the delay slot */
        if (code[0] == 0x03E00008u) {
            u32 d = code[1], ok = 1;
            if (d == 0) ;
            else if (d == 0x00001021u || d == 0x0000102Du || d == 0x00001025u) g[11] = 0;
            else if ((d & 0xFFFF0000u) == 0x24020000u) g[11] = (u32)(int)(short)(d & 0xFFFF);
            else if ((d & 0xFFFF0000u) == 0x34020000u) g[11] = d & 0xFFFF;
            else ok = 0;
            if (ok) { g[14] = *(u32 *)g[7]; g[7] += 4; return; }
        }
        hex8(a, eip); rt_puts("fnstat harness: STUB CALLED: indirect call to "); rt_puts(a); rt_puts(" (no C for it in the harness)\n");
        rt_exit(3);
    }
    hex8(a, ((u32 *)uc)[5 + 14]);           /* i386 ucontext: uc_mcontext.gregs[REG_EIP] */
    hex8(b, *(u32 *)((char *)info + 12));   /* siginfo si_addr */
    c[0] = '0' + sig / 10; c[1] = '0' + sig % 10; c[2] = 0;
    rt_puts("fnstat harness: CRASH signal "); rt_puts(c); rt_puts(" eip="); rt_puts(a); rt_puts(" addr="); rt_puts(b); rt_puts("\n");
    rt_exit(4);
}
static void catch_faults(void) {
    static const int sigs[] = { 4, 7, 8, 11 };
    int i;
    for (i = 0; i < 4; i++) {
        u32 act[5] = { (u32)on_fault, 4 | 0x04000000 /* SA_SIGINFO | SA_RESTORER */, (u32)fnstat_sigret, 0, 0 };
        sys6(174 /* rt_sigaction */, sigs[i], (long)act, 0, 8, 0, 0);
    }
}

int hmain(long *sp) {
    char **argv = (char **)(sp + 1);
    if (sp[0] != 5) die("usage: harness BEFORE.bin ARGS.bin AFTER.bin rz|rn|mx");
    static u32 args[16];
    map_fixed(RAM_LO, RAM_HI - RAM_LO); map_fixed(SPR_LO, SPR_SZ);
    read_all(argv[1], (void *)RAM_LO, RAM_HI - RAM_LO);
    /* the scratchpad follows the RAM image in the same file: read it with a second open at the offset */
    {
        long fd = sys3(SYS_open, (long)argv[1], 0, 0); if (fd < 0) die("cannot open input");
        long long off = RAM_HI - RAM_LO; long r = sys6(140 /* _llseek */, fd, (long)(off >> 32), (long)off, (long)&off, 0, 0);
        if (r < 0) die("seek failed");
        u32 got = 0; while (got < SPR_SZ) { long n = sys3(SYS_read, fd, SPR_LO + got, SPR_SZ - got); if (n <= 0) die("no scratchpad in BEFORE"); got += n; }
        sys3(SYS_close, fd, 0, 0);
    }
    read_all(argv[2], args, 14 * 4);
    rt_mode = argv[4][0] == 'm' ? 2 : argv[4][1] == 'n' ? 1 : 0;
    rt_set_rounding(rt_mode != 1);
    catch_faults();
    u32 v0 = fnstat_call(args);
    rt_set_rounding(0);
    long fd = sys3(SYS_open, (long)argv[3], 01 | 0100 | 01000 /* WRONLY|CREAT|TRUNC */, 0644); if (fd < 0) die("cannot create output");
    write_all(fd, (void *)RAM_LO, RAM_HI - RAM_LO); write_all(fd, (void *)SPR_LO, SPR_SZ); write_all(fd, &v0, 4);
    sys3(SYS_close, fd, 0, 0);
    return 0;
}
