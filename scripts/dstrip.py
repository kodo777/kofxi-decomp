"""dstrip.py OBJ: dead-strip stand-in (docs/TOOLS.md "Dead-stripped functions").

The original linker drops functions nothing references, but such a function was still compiled and can change how the compiler
allocates registers in the functions after it (docs/MWCC-LEARNINGS.md "Double state"). A unit that needs one defines it as
`static ... dstrip_<name>(...)` under #ifdef __MWERKS__; gap.sh passes the object through this script, which renames the function's
.text section to .dstrip, dropped by the splat linker script's /DISCARD/.

Each dstrip_ function symbol is mapped to its section by its own st_shndx (never by section order). Refuses (exit 1, object left
unchanged) when the unit (DSTRIP_UNIT, set by gap.sh) is not listed in config/dstrip_units.txt (human-only), when that section is not a .text section of its own (any other function symbol in it), or when anything outside it and
the per-function .mwcats tables references it."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools', 'mwccgap'))
from mwccgap.elf import Elf, FUNCTION_ST_INFOS

p = sys.argv[1]
e = Elf(open(p, 'rb').read())
funcs = [(i, s) for i, s in enumerate(e.symtab.symbols) if s.st_info in FUNCTION_ST_INFOS]
strip = [(i, s) for i, s in funcs if s.name.startswith('dstrip_')]
if not strip:
    sys.exit(0)
name = lambda sec: e.shstrtab.get_symbol_by_index(sec.sh_name)      # TextSection.from_section drops .name
die = lambda m: sys.exit('dstrip.py: %s: %s' % (p, m))
unit = os.environ.get('DSTRIP_UNIT', '')
lst = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'config', 'dstrip_units.txt')
allowed = {l.split()[0] for l in open(lst) if l.strip() and not l.startswith('#')} if os.path.exists(lst) else set()
if unit not in allowed:
    die('unit %r defines %s but is not listed in config/dstrip_units.txt (human-only)' % (unit, ', '.join(s.name for _, s in strip)))
secs = {}
for i, s in strip:
    sec = e.sections[s.st_shndx] if 0 < s.st_shndx < len(e.sections) else None
    if sec is None or name(sec) != '.text':
        die('%s is not in a .text section (section %d %s)' % (s.name, s.st_shndx, name(sec) if sec else '?'))
    others = [t.name for _, t in funcs if t.st_shndx == s.st_shndx and t is not s]
    if others:
        die('%s shares its section with %s: not a function of its own' % (s.name, ', '.join(others)))
    secs[s.st_shndx] = s.name
syms = {i for i, s in enumerate(e.symtab.symbols) if s.st_shndx in secs}   # the functions and their section symbols
for r in e.get_relocations():
    if r.sh_info in secs or name(e.sections[r.sh_info]) == '.mwcats':   # its own relocations; CodeWarrior's tables (discarded too)
        continue
    for rel in r.relocations:
        if rel.symbol_index in syms:
            die('%s is referenced from section %d (%s): not dead' % (rel.symbol, r.sh_info, name(e.sections[r.sh_info])))
for n in secs:
    e.sections[n].name = '.dstrip'
    e.sections[n].sh_name = e.add_sh_symbol('.dstrip')
open(p, 'wb').write(e.pack())
