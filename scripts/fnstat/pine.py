"""Minimal PINE client for PCSX2 (the emulator's IPC: Settings > Advanced > Enable PINE, slot 28011 by default).
Protocol: request = u32 total size (LE, includes itself) + commands (opcode byte + args); reply = u32 size + u8 result (0 ok, 0xFF fail)
+ each command's answer in order. Opcodes: Read8..Read64 = 0..3 (u32 addr), Write8..Write64 = 4..7 (u32 addr + value), Version = 8,
Title = 0xB, ID = 0xC, Status = 0xF (0 running, 1 paused, 2 shutdown). PCSX2 caps a request at 650000 bytes and a reply at 450000.
Socket: $XDG_RUNTIME_DIR/pcsx2.sock (pcsx2.sock.<slot> for another slot); the flatpak also exposes it under
$XDG_RUNTIME_DIR/app/net.pcsx2.PCSX2/. Read-only use plus single-word mailbox writes (scripts/fnstat/fnstat.py).
PCSX2 serves one connection at a time (a second one gets no answer while the first is open): one Pine per process."""
import os, socket, struct

READ8, READ16, READ32, READ64, WRITE8, WRITE16, WRITE32, WRITE64, VERSION, TITLE, ID, STATUS = 0, 1, 2, 3, 4, 5, 6, 7, 8, 0xB, 0xC, 0xF
MAX_REPLY = 450000
TIMEOUT = 15          # seconds for one reply (a 450000-byte read is well under that)

def socket_paths(slot=28011):
    """where the socket may be: our own runtime dir (native PCSX2, or inside the flatpak sandbox), then the flatpak sandbox's runtime
    dir seen from the host through /proc/<pid>/root of a running pcsx2-qt (works when the kernel lets us into its mount view)"""
    rt = os.environ.get('XDG_RUNTIME_DIR', '/run/user/%d' % os.getuid())
    name = 'pcsx2.sock' if slot == 28011 else 'pcsx2.sock.%d' % slot
    out = [os.path.join(rt, name), os.path.join(rt, 'app', 'net.pcsx2.PCSX2', name), os.path.join('/tmp', name)]
    for pid in (x for x in os.listdir('/proc') if x.isdigit()):
        try:
            if open('/proc/%s/comm' % pid).read().strip().lower().startswith('pcsx2'):
                out.append('/proc/%s/root/run/user/%d/%s' % (pid, os.getuid(), name))
        except OSError: pass
    return out

class Pine:
    def __init__(self, slot=28011, path=None):
        cands = [path] if path else socket_paths(slot)
        for p in cands:
            try:
                if p and os.path.exists(p):
                    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM); s.settimeout(TIMEOUT); s.connect(p); self.s, self.path = s, p; return
            except OSError: continue
        raise ConnectionError('no PCSX2 PINE socket (enable PINE in PCSX2 settings; tried %s)' % ', '.join(c for c in cands if c))

    def close(self):
        try: self.s.close()
        except OSError: pass

    def _xfer(self, body, reply_len):
        self.s.sendall(struct.pack('<I', len(body) + 4) + body)
        buf, intr = b'', False
        while True:             # a Ctrl-C while waiting still takes this reply in, so the next request does not read it as its own
            try:
                while len(buf) < 4: buf += self._recv(65536)
                n = struct.unpack_from('<I', buf)[0]
                while len(buf) < n: buf += self._recv(min(1 << 20, n - len(buf)))
                break
            except KeyboardInterrupt: intr = True
        if intr: raise KeyboardInterrupt
        if buf[4] != 0: raise IOError('PINE command failed')
        return buf[5:n]

    def _recv(self, n):
        try: r = self.s.recv(n)
        except socket.timeout: raise ConnectionError('PCSX2 did not answer a PINE request within %d s (%s)' % (TIMEOUT, self.path)) from None
        if not r: raise ConnectionError('PCSX2 closed the PINE socket (%s)' % self.path)
        return r

    def status(self): return self._xfer(bytes([STATUS]), 4)[0]
    def title(self):
        r = self._xfer(bytes([TITLE]), 0); n = struct.unpack_from('<I', r)[0]; return r[4:4 + n].rstrip(b'\0').decode(errors='replace')
    def read32(self, a): return struct.unpack('<I', self._xfer(struct.pack('<BI', READ32, a), 4))[0]
    def write32(self, a, v): self._xfer(struct.pack('<BII', WRITE32, a, v & 0xFFFFFFFF), 0)
    def write64(self, a, v): self._xfer(struct.pack('<BIQ', WRITE64, a, v & 0xFFFFFFFFFFFFFFFF), 0)   # one store: both words at once

    def read(self, addr, size, progress=None):
        """size bytes from EE address addr (8-byte aligned), Read64 commands batched up to the reply cap."""
        assert addr % 8 == 0 and size % 8 == 0
        out = bytearray(); per = MAX_REPLY // 8 - 16
        for off in range(0, size, per * 8):
            n = min(per, (size - off) // 8)
            body = b''.join(struct.pack('<BI', READ64, addr + off + 8 * i) for i in range(n))
            out += self._xfer(body, 8 * n)
            if progress: progress(off + 8 * n, size)
        return bytes(out)
