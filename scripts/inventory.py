"""Map functions in the Ghidra export to the strings they reference and tag them by library family.
Usage: python3 -I scripts/inventory.py > /path/to/out.tsv   (needs orig/SLPS_256.60{,.c})"""
import os, re, sys
ELF, SRC = os.environ.get('ORIG', 'orig/SLPS_256.60'), 'orig/SLPS_256.60.c'
elf = open(ELF, 'rb').read()
def cstr(a):
    o = a - 0xFFF00
    if not 0x100 <= o < len(elf): return None
    e = elf.find(b'\0', o)
    s = elf[o:e]
    return s.decode('latin1') if 3 <= len(s) < 200 and all(32 <= c < 127 or c in (9, 10) for c in s) else None
FAM = [  # (family, regex on referenced string) - first hit wins; order matters
 ('ssl/crypto', r'SSL|TLS|X509|RSA|DSA|DES|MD5|SHA|asn1|ASN1|EVP|PEM|BIO|certificate|OBJ_|bn_|BN_|ERR_|CRYPTO|bio:|ec_'),
 ('network', r'http|HTTP|netcnf|ppp|PPP|DHCP|dhcp|DNS|dns|socket|eenet|smap|inet|NF\\|kddi|NET_MES|dnas|DNAS|ADHOC|sceNet'),
 ('sony-sdk', r'^sce|^Sce|libpad|libmc|libcdvd|Libcdvd|libgraph|libipu|libmpeg|sceMpeg|bind error|IOP|iop|sceSif|sceCd|sceGs|sceDma|sceVu|sceSd|PsII'),
 ('cri-adx/sound', r'ADX|adx|CRI|SRD:|DTR_|SOUND|ADXM|sjd|SJ|mps|MPS'),
 ('msl/runtime', r'bug in vfprintf|\bnan\b|inf\b|0123456789ABCDEF|0123456789abcdef|Unknown error|^C$|POSIX'),
]
if not os.path.exists(SRC): print('inventory.py: %s not found (the Ghidra export is local only), skipping' % SRC, file=sys.stderr); sys.exit(0)
fn, funcs, hdr = None, {}, re.compile(r'^[A-Za-z_][^;(]*\b(FUN_[0-9a-f]{8})\(.*\)\s*$')
lit = re.compile(r'0x(3[5-9a-f][0-9a-f]{4}|40[0-5][0-9a-f]{3})\b')
for line in open(SRC, encoding='utf-8', errors='replace'):
    m = hdr.match(line.rstrip())
    if m:
        fn = m.group(1); funcs[fn] = {'strs': [], 'calls': set(), 'lines': 0}; continue
    if fn is None: continue
    d = funcs[fn]; d['lines'] += 1
    for h in lit.findall(line):
        s = cstr(int(h, 16))
        if s and len(s) >= 5: d['strs'].append((int(h, 16), s))
    d['calls'].update(re.findall(r'\b(FUN_[0-9a-f]{8})\(', line))
for n, d in funcs.items():
    fam = '-'
    for f, rx in FAM:
        if any(re.search(rx, s) for _, s in d['strs']): fam = f; break
    print('\t'.join([n[4:], fam, str(d['lines']), str(len(d['calls'])), '|'.join(s.replace('\n', '\\n')[:50] for _, s in d['strs'][:3])]))
