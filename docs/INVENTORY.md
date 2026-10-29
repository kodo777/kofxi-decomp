# SLPS_256.60 inventory (Phase 1, calibration only)

Source: `analysis/work/SLPS_256.60` (VER 1.03) and the Ghidra export `SLPS_256.60.c` (2026-10-28, FUN_ names).
Regenerate the per-function table with `python3 -I scripts/inventory.py`.
No disassembler is installed, so everything below comes from the Ghidra C export and raw ELF strings. No bytes have been compared yet.

## Counts
- Text/data block: one RWX segment 0x00100000-0x004056FF (3,168,000 bytes). Code runs from 0x100000 to about 0x35A000. Read-only data and library strings follow, with pools interleaved.
- Functions in the export: 9,549 distinct `FUN_` definitions, plus the few already renamed (`entry`, `main`, ...). 9,293 had a header my parser could read for string-reference tagging (the other 256 are multi-line headers or empty bodies; they still count in the 9,549).
- Tagged by a referenced string: 287 (about 3%). **The other ~9,000 are unclassified.** Strings are a sparse signal, so the ranges below are string-anchored clusters, not full coverage.

## Key finding: libraries here were built with GCC, not CodeWarrior
- `.comment` says `MW MIPS C Compiler (2.4.1.01)`, but the embedded library strings say otherwise:
  - `Append: GCC2096 SCE3020` appears 10 times in the CRI/SCE library rodata (0x3e73b9-0x3ee815). That is GCC 2.96 with SCE SDK 3.0.2.
  - Sony library tags: `PsIIlibgraph3100`, `PsIIlibcdvd 3100`, `PsIIlibpad`, `PsIIlibmc`, `PsIIlibkernl`, `PsIIlibipu`, `PsIInetcnfif`, `PsIIlibeenet`, `PsIIlibhttps` (SDK 3.1.0), at 0x358400-0x3c0698.
- Inference, not yet verified from instructions: Sony SDK, CRI and OpenSSL objects are prebuilt libs linked in. Only the game's own code is likely CodeWarrior output. Calibration against public library source therefore tests the wrong compiler unless a function is shown to be CW-built.
- The CRI/Sony libs are not public source in any case.

## Address ranges
Confidence: **H** = string evidence in the range, **M** = clustering or position only, **L** = guess.

| Range | Class | Conf | Evidence |
|---|---|---|---|
| 0x100000-0x100230 | Sony crt0 | M | `entry` at 0x100008 (BSS clear, syscalls, FlushCache, main, exit) |
| 0x1004d8-0x1004d8 | Sony SDK (libgraph) | H | refs `sceGsDefDispEnv:Not support displaymode` |
| 0x108488-0x109d78 | Sony SDK (libmpeg/libipu) | H | refs `_sceMpegSliceA0(): error happens`, `sceMpegGetPicture is aborted` |
| 0x119130-0x11efb8 | Sony SDK (libsd/libcdvd/libpad/libmc) | H | `sceSdRemoteInit() RPC bind error`, `Libcdvd bind err ...`, `libpad:`, `bind error libmc` |
| 0x127000-0x12c000 | libc string/stdio (non-MSL) | M | memset-like 0x1272d8 (564 callers), memcpy-like 0x127120 (311), `strcmp` 0x129e28, `printf` 0x1284a8; vfprintf refs `bug in vfprintf: bad base`, which is a newlib string, not MSL's |
| 0x14a9c0-0x14e3f0 | CRI ADX / game sound glue | H | `ADXF : ADXF_ReadNw Read Err!!`, `SOUND : %s`, `FgtID Over` (`FgtID` is a game term, so partly game code) |
| 0x1a0000-0x1a8000 | **Game** boot and scene flow | H | `main` 0x1a1600, `setSceneId` 0x1a0530, `IOP Initializing...`, DNAS/NET_MES loaders |
| 0x1ab000-0x1cd908 | CRI ADX/SFD middleware | H | 83 functions refer to `ADX`/`CRI-MW`/`mw_sfd_*` strings |
| 0x1dcb30-0x1e7ee0 | CRI middleware | H | `E0203263 mw_sfd_start_ex: RESET failed`, `E211151 ADXF_GetFnameRangeEx() faild`, `DEC ERROR` |
| 0x209a40-0x209b00 | Game, network UI | H | `https://www11.kddi-mmbb.jp/.../CRS-top.jsp` (game logic, not the library) |
| 0x21f018-0x240d78 | Network: libeenet/netif | H | `libeenet_pool`, `netIFSetParam` |
| 0x25c8b8-0x274e90 | Network: libeenet core | H | `SceEENetThreadListSema`, `*** libeenet %s ***` |
| 0x27bee0-0x27d960 | Network: DNAS2 | H | `SceDNAS2AuthSema9` (PsIIdnas2no tag at 0x3a2d48) |
| 0x286b68-0x2c5820 | SSL/crypto: OpenSSL | H | assert paths `./bn/../bn/bn_lib.c`, `./crypto/asn1/x_x509.c`, `X509 CRL`, `Enter PEM pass phrase:`, `ALL:!ADH:RC4+RSA:+HIGH...`, `SSLv2/SSLv3/TLSv1` |
| 0x2e56c8-0x2eb598 | Network: eenetctl/netcnf | H | `eenetctl: if %d, type: %d, mtu: %d`, `pppoe` |
| 0x2f2178-0x2fbda0 | Network/SSL: libhttps + OpenSSL tail | H | `HTTPS`, `sceHTTPO_SSLFlags`, `zlib compression` (an OpenSSL comp-method name only, not zlib code) |
| 0x300000-0x35A000 | **Game** (mostly) | M | scenes at 0x30d6c0, 0x30d750, 0x328c70-0x329670, 0x329670, 0x353fc0; includes the `FUN_0030xxxx` match/scene code |
| 0x358400-0x3c0698 | Library version tags | H | the `PsII*3100` strings listed above (data, not code) |
| 0x3d9990-0x405700 | Library rodata + game data | H | densest strings; `SceStdio*Sema`, `SOUND :`, `GAME : BATTLE START %d`, SSL tables |

Not covered (**unknown**): the large spans 0x100230-0x127000, 0x12c000-0x14a000, 0x150000-0x1a0000, 0x1e8000-0x209000, 0x241000-0x25c000, 0x275000-0x27bee0, 0x2c6000-0x2e5000, 0x2fc000-0x300000, and most of the function bodies inside the ranges above. These are mostly game code and Sony kernel-wrapper libs, but nothing yet separates them.
The "Game" rows are the only ones where CW output is plausible, and that is an inference.

## Next steps to firm this up
1. Install a MIPS disassembler (see the `calibrate.py` request). Then check prologue/epilogue style per range: CW and GCC 2.96 differ visibly in register saves and delay-slot filling. That would turn "libs are GCC" from inference into fact.
2. Use the PsII tags' link order to bound the Sony libs.
3. Run library-signature matching (call-graph shape) on the 0x1ab000-0x1cd908 and 0x127000 clusters.

## Calibration candidates (public-source functions)
Status: none has been verified against any compiler. "Source" means the public code the function would come from.

| Address | Function | Source | Evidence | Usable for CW calibration? |
|---|---|---|---|---|
| 0x127120 | memcpy-like | SCE libc, hand-written asm | 311 callers; unrolled 32-byte loop, 16-byte aligned fast path with `ld`/`sd` | **No**: hand asm, not compiler output |
| 0x1272d8 | memset-like | SCE libc, hand-written asm | 564 callers, `(dst, byte, uint n)` shape | **No** (same) |
| 0x12a0f8 | strlen-like | SCE libc, hand-written MMI | `pcpyld`/`psubb` intrinsics in the Ghidra output | **No** (same) |
| 0x129e28 | strcmp | SCE libc | named from caller shape in FINDINGS.md | Probably no; check once disassembled |
| 0x1284a8 / 0x12bf40 | printf / vfprintf | newlib-style `vfprintf.c` | string `bug in vfprintf: bad base` at 0x3dbb70, referenced from 0x12bf40 | **No**: newlib built by GCC; MSL's `vfprintf` has no such string |
| 0x286b68 and the 0x286b68-0x2c5820 cluster | OpenSSL (`bn_lib.c`, `x_x509.c`, `x_crl.c`, `x_pubkey.c`, `pem`) | OpenSSL 0.9.x | `__FILE__` assert strings such as `./bn/../bn/bn_lib.c`; the exact version is unconfirmed | **Excluded by CLAUDE.md** unless you ask; likely GCC-built too |
| 0x2af8c8-0x2ba7d0 | OpenSSL `ssl/` (cipher list, alerts) | OpenSSL 0.9.x | `ALL:!ADH:RC4+RSA:+HIGH:+MEDIUM:+LOW:+SSLv2:+EXP`, `SSL alert number` | Same |

Negative results: no zlib, libpng, JPEG or MSL strings found. The only "zlib" string is the OpenSSL compression-method name. There is no `Metrowerks`, `__MWERKS__` or `MSL` string either.

**Consequence:** there is no confirmed public-source function compiled by CodeWarrior in this binary. The compiler test needs one of these:
- (a) a game function that is identical to public code. Unlikely, and none has been found.
- (b) a small, simple game function whose source we write by hand and whose match across builds and flags we use as the signal. A function with a unique shape (e.g. a leaf with a loop and a few branches) can distinguish compiler builds just as well. This is how most PS2 CW matching projects calibrate.
- (c) evidence that the game linked MSL (`qsort`, `memcpy` in C, `rand`). That needs the disassembler to settle.

---
# Update 2: game vs library estimate (disassembler, call graph, codegen fingerprint)

Scripts: `scripts/fingerprint.py` -> `build/fp.tsv`; `scripts/segment.py [stay]` -> `build/segments.tsv`; call-graph pass inline (see LOG). All outputs are git-ignored.

## Method
1. **Codegen fingerprint.** CodeWarrior leaves most delay slots empty; the GCC-built Sony/CRI/OpenSSL code fills slots. (Correction 2026-10-30: CodeWarrior DOES emit branch-likely, 16 matched CW units contain beql/bnel, so branch-likely is not a fingerprint; the fitted rates were 0.21 vs 0.18, i.e. no signal. The HMM no longer uses it, see docs/CLASSIFICATION.md.) Per function I count control transfers (branches, `jal`) with a `nop` delay slot. Known-game (scene functions from SCENES.md, 35 functions) vs known-library (string-tagged CRI/SSL/SDK/network, 286 functions): nop-slot ratio 0.56 / 0.44 (branch / jal) for game vs 0.07-0.18 / 0.12-0.21 for libraries.
2. **HMM over address order.** Two states (game, lib), binomial emissions on nop-slot counts and on 16-alignment of the start (branch-likely dropped 2026-10-30), sticky transitions (0.995), parameters fitted by EM (game: nop 0.33; lib: nop 0.09). This encodes your link-order assumption: blocks, not scattered functions.
3. **Call graph.** `jal` edges plus `lui`+`addiu/ori` code-pointer constants plus pointer words in the data area. A "game" label with p<0.8 whose callers are all library flips to library, and vice versa (186 flips).
4. Validation (not independent, the training signal overlaps): all 33 scene functions land in game; 154-159 of 184 CRI/SSL/SDK-tagged functions and 91 of 102 network-tagged land in lib. The misses are partly legitimate game glue inside those clusters (`SOUND :`, `FgtID`), so the true error is lower, but small functions (< 6 branches/calls: 5,528 of 9,758) carry almost no signal and take their label from neighbours.

## Result
- Functions found: **9,758** (9,549 Ghidra `FUN_` + 209 more `jal` targets that Ghidra had not split out), covering 0x100000-0x35A000 (2,465,784 bytes).
- After HMM + call-graph propagation: **about 2,955 game functions (30%), 6,803 library (70%)**; game is **about 875 KB of 2,466 KB (35%)**.
- Range: ~2,700 to ~3,500 functions. Lower bound = HMM at stickiness 0.97 (2,747). Upper bound adds the 544 "lib" functions that only game code calls (probably small leaf helpers the fingerprint cannot see).
- 1,206 functions have no caller and no pointer reference at all (166 labelled game, 1,040 lib): dead code, indirect calls through tables outside the scanned area, or library entry points. They are inside the estimate above.

## Layout (HMM runs, stickiness 0.995; see `build/seg_0.995.txt`)
| Range | Label | Notes |
|---|---|---|
| 0x100000-0x12ef50 | lib (Sony crt0 + libgraph/libdma/libcdvd/libpad/libmc + libc) | game pockets at 0x10b738-0x10d960, 0x111b48 and 0x118058 (~20 KB) are probably misclassified small libs, unverified |
| 0x12ef50-0x1a0e50 | **game** (mixed with several lib-looking runs) | the main game block: 0x12ef50-0x16b760 and 0x1709d0-0x19f690 are mostly game; 0x16b760-0x170970 (90 funcs) and 0x159380-0x161040 look lib |
| 0x1a0e50-0x1a57f0 | game | main, boot, scene flow |
| 0x1a81e8-0x203300 | lib (CRI ADX/SFD middleware, ~340 KB) | consistent with the string evidence |
| 0x203a70-0x20a420 | game | includes the `kddi-mmbb` network UI |
| 0x20ed00-0x2fdfa0 | lib (libeenet, DNAS, OpenSSL, libhttps, netcnf) | ~950 KB; game pockets at 0x221be8, 0x274020 (~11 KB) and 0x2da1e0 need checking |
| 0x2fdff0-0x358000 | **game** | second block, ~430 KB; includes scenes 0x30d6c0, 0x328e10, 0x329670 |

So link order is **not** "game first, libraries after": Sony SDK, then game, then CRI + network libs, then game again. The second game block (0x2fdff0+) lies after the network libs; it may be a second group of object files or a separately linked archive.

## What this changes
- The real size of the project is about 3,000 functions and 0.9 MB of code, not 9,758. All of the "lib" ranges stay as assembly.
- The earlier Phase 1 table said 0x300000-0x35A000 and 0x1a0000 are game: confirmed. It missed the 0x12ef50-0x19f690 game block, which is the biggest.
- Caveat on method: the fingerprint says "looks GCC-built", not "is library". A game function written in a CW build with different delay-slot behaviour would be mislabeled. Use it to prioritise, then confirm by calibrating against the CW build (docs/CALIBRATION.md).
