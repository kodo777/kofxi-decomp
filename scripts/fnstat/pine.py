"""Minimal PINE client for PCSX2 (the emulator's IPC: Settings > Advanced > Enable PINE, slot 28011 by default).
Protocol: request = u32 total size (LE, includes itself) + commands (opcode byte + args); reply = u32 size + u8 result (0 ok, 0xFF fail)
+ each command's answer in order. Opcodes: Read8..Read64 = 0..3 (u32 addr), Write8..Write64 = 4..7 (u32 addr + value), Version = 8,
Title = 0xB, ID = 0xC, Status = 0xF (0 running, 1 paused, 2 shutdown). PCSX2 caps a request at 650000 bytes and a reply at 450000.
Socket: $XDG_RUNTIME_DIR/pcsx2.sock (pcsx2.sock.<slot> for another slot); the flatpak also exposes it under
$XDG_RUNTIME_DIR/app/net.pcsx2.PCSX2/. Read-only use plus single-word mailbox writes (scripts/fnstat/fnstat.py)."""
import os, socket, struct

READ8, READ16, READ32, READ64, WRITE8, WRITE16, WRITE32, WRITE64, VERSION, TITLE, ID, STATUS = 0, 1, 2, 3, 4, 5, 6, 7, 8, 0xB, 0xC, 0xF
MAX_REPLY = 450000

def socket_paths(slot=28011):
    rt = os.environ.get('XDG_RUNTIME_DIR', '/run/user/%d' % os.getuid())
    name = 'pcsx2.sock' if slot == 28011 else 'pcsx2.sock.%d' % slot
    return [os.path.join(rt, name), os.path.join(rt, 'app', 'net.pcsx2.PCSX2', name), os.path.join('/tmp', name)]

class Pine:
    def __init__(self, slot=28011, path=None):
        cands = [path] if path else socket_paths(slot)
        for p in cands:
            if p and os.path.exists(p):
                self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM); self.s.connect(p); self.path = p; return
        raise ConnectionError('no PCSX2 PINE socket (enable PINE in PCSX2 settings; tried %s)' % ', '.join(c for c in cands if c))

    def _xfer(self, body, reply_len):
        self.s.sendall(struct.pack('<I', len(body) + 4) + body)
        buf = b''
        while len(buf) < 4: buf += self.s.recv(65536)
        n = struct.unpack_from('<I', buf)[0]
        while len(buf) < n: buf += self.s.recv(1 << 20)
        if buf[4] != 0: raise IOError('PINE command failed')
        return buf[5:n]

    def status(self): return self._xfer(bytes([STATUS]), 4)[0]
    def title(self):
        r = self._xfer(bytes([TITLE]), 0); n = struct.unpack_from('<I', r)[0]; return r[4:4 + n].rstrip(b'\0').decode(errors='replace')
    def read32(self, a): return struct.unpack('<I', self._xfer(struct.pack('<BI', READ32, a), 4))[0]
    def write32(self, a, v): self._xfer(struct.pack('<BII', WRITE32, a, v & 0xFFFFFFFF), 0)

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
