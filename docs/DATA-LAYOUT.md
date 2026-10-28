# Data region layout (0x358400-0x4056FF), rodata/data boundary estimate

The ELF has no section headers (the three it lists are `.comment`, `.reginfo` and an empty program block), so the boundary has to be inferred.
Method: `scripts/dataref.py` scans all code for `lui` + (load | store | addiu/ori) pairs that point into the region (10511 references)
and classifies them: load, store, address taken (with a printable-string test), and runs of code pointers (jump tables / function-pointer tables).

## Evidence
| 64 KB block | loads | stores | address-taken | of which strings | pointer tables |
|---|---|---|---|---|---|
| 0x358400 | 429 | 130 | 601 | 17 | 36 |
| 0x368400 | 82 | 40 | 188 | 0 | 1 |
| 0x378400 | 187 | 73 | 195 | 4 | 9 |
| 0x388400 | 86 | 59 | 142 | 1 | 3 |
| 0x398400 | 553 | 347 | 526 | 4 | 28 |
| 0x3A8400 | 144 | 44 | 165 | 1 | 48 |
| 0x3B8400 | 182 | 50 | 254 | 1 | 12 |
| 0x3C8400 | 350 | 33 | 501 | 44 | 7 |
| 0x3D8400 | 18 | 2 | 462 | 452 | 93 |
| 0x3E8400 | 76 | 2 | 287 | 2238 | 74 |
| 0x3F8400 | 25 | 1 | 394 | 1121 | 106 |

- Stores are frequent from the start of the region up to 0x3D4630 (the last write targets are the buffers at 0x3D40A0-0x3D4630: `gss.fine-net.com`, the `000.000.000.000` templates and a table the network code fills in). Above 0x3D4700 there are **only 5 store targets** in 0x6D000 bytes: 0x3D9650, 0x3E0008, 0x3F0000/0x3F0004 and 0x400000. Checked by hand, 0x3D9650 (`sw s0` in game code) and 0x3F0000 (a struct filled in the network library) are genuine writes; so the upper part is not purely read-only.
- Strings start to dominate at 0x3D8400 (452 of 462 address-taken refs, then 2,238 and 1,121 in the next blocks); the first library message string is `sceGsDefDispEnv` at 0x3D9990, and the game's own jump table (the one in `FUN_0014d580`, compiled by CodeWarrior as `.rodata`) is at 0x3DCF90.
- The content is continuous tables on both sides of the estimate; there is no padding gap or marker.

## Result
- **Estimate: writable `.data` = 0x358400-0x3D46FF, `.rodata` = 0x3D4700-0x4056FF.** `.data` comes first, `.rodata` second (the reverse of the usual order; splat's `section_order` is set to match). The point 0x3D4700 is the first 16-byte boundary after the last write cluster; the true boundary may lie anywhere between 0x3D4640 and about 0x3D9000.
- The five stray write targets above the estimate mean the real layout is probably not two clean blocks: some libraries' `.data` (network, HTTPS) seem to sit inside the rodata area. They will show up as small exceptions when the region is split per file. Nothing in the image depends on them being right; this only affects section labels.
- Known to be unreliable: 0x3D0000-0x3D4700 contains game strings (`PACK\FIGHT.BCC`, `STAND`, `RECOVERY`) that CodeWarrior would normally put in `.rodata`; they are probably `char[]` initialisers or arrays in `.data`.

## What changed in the build
- `config/splat.yaml`: `data0` (0x358400-0x3D46FF, asm `.word`), `rodata0` (0x3D4700-0x3DCF8F, `rodatabin`), the jump table of `FUN_0014d580` as the C object's real `.rodata`, `rodata1` (0x3DCFC0-0x4056FF, `rodatabin`), `section_order: .text .data .rodata .bss`.
- The Makefile no longer renames the C objects' `.rodata` to `.data`.
- splat's `rodata` segment type was tried first and rejected: it changed the size by 0x120 bytes (string padding), so the read-only region is raw bytes (`rodatabin`, assembled as `.incbin` into `.rodata`) until it is split further by hand.
- Verified: `make verify` is byte-identical.
