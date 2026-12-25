# M2: audio in the native port (plan, 2026-12-25; not started)

Status: plan only, for review. Nothing here is implemented. Builds on PORT-DESIGN.md section 7 (sound: CRI ADX on our decoder)
and the M0 state of port/cri/adx.c and port/sdk/sdr.c (every call accepted, silent).

## 1. What the game's sound stack is (known, and what step 0 must confirm)

Known from the ELF and the boot census:
- **Everything is CRI ADX.** The IOP module table (`g_366440`) loads LIBSD, SDRDRV and CRI_ADXI; the MIDI/synth modules on the
  disc (ezmidi, modhsyn, modmidi) are never loaded. Music streams from `data/zdx/kofxibgm.afs` (an ADXF partition over the only
  AFS); voices and effects play from memory (`ADXT_StartMemIdx` per PORT-DESIGN.md).
- **Library versions** (their error strings): ADXF/PS2EE 7.44, ADXT/PS2EE 9.71, CVFS 2.53, SJ 6.36, ADXRT 3020. "PS2EE" means the
  ADX decoding runs on the EE; CRI_ADXI on the IOP receives PCM and feeds the SPU2 (to confirm in step 0).
- **libsd is used only for setup**: `snd_init` sends 19 `sceSdRemote` commands through SDRDRV (master volume 0x3FFF, effect mode
  and depth). No game code keys SPU2 voices directly (to confirm: a census of every `sceSdRemote` call site and argument).
- **The game's own sound code** (`snd_*`, matched C or verified attempts: 0x14E3F0 resolver, 0x14CF30, ...) only calls the CRI
  API: create players, start by AFS index or memory index, stop, volume/pan, status and time queries.

Step 0 (census, CPU only, before any code):
1. Every CRI and libsd entry point the game reaches, with call counts and argument ranges (portcensus.py already lists 33 CRI
   functions; add the reached-at-runtime set from a route run with PORT_STUBS-style logging on the CRI layer).
2. Where decoding happens: follow ADXT's server step (the ADXM vsync/main-thread steps 0x1B3F90/0x1B3FA8) to the SJ ring
   buffers and the RPC to CRI_ADXI; confirm the EE writes 16-bit PCM and what rate/channels it sends.
3. The sound data inventory on the disc: ADX files in the AFS (count, sample rates, channels, loop points), and the in-memory
   effect banks (file names, how `ADXT_StartMemIdx` indexes them).
4. Every game decision that depends on sound state: `ADXT_GetStat`/`ADXT_GetTime` results feeding scene logic (waiting for a
   voice or jingle to end, music sync). These decide what must be exact (section 3).

## 2. Emulate vs reimplement

Reimplement (host C, written from documentation and observed behaviour):
- **The CRI API the game calls** (port/cri): ADXT players, ADXF partitions and reads, ADXM/SVM setup as no-ops with the same
  return values, cvFs/DVCI file lookup through the ISO reader. Same handle lifetimes, status codes and status *timing*
  (section 3), so game code runs unchanged.
- **The ADX decoder** (port/audio): 4-bit ADPCM, per-frame scale, two fixed-point prediction coefficients derived from the
  header's cutoff frequency, loop start/end from the header, the encryption-free variant only unless the census finds otherwise.
- **The mixer and output**: one voice per ADXT handle, the game's volume (ADX dB units) and pan converted as CRI does, a master
  gain from the `sceSdRemote` master volume, 48 kHz output through SDL3.

Do not emulate:
- The IOP, SDRDRV, CRI_ADXI or the SPU2 voice engine. With all sound arriving as PCM from the EE, an SPU2 model would only add
  resampling, ADSR and reverb that ADX playback does not use, except the effect (reverb) setting below.

Optional, behind a check:
- **SPU2 reverb** (the effect mode and depth `snd_init` sets): the algorithm and presets are documented (SPU reverb
  register model). Off by default until a PCSX2 comparison shows the game audibly uses it; tagged `PCSX2-reference` if only
  PCSX2 decides a detail.
- **SFD movies**: not needed if the census confirms no Sofdec stream is played (DEMO/OPENING.GRC is the game's own format).

## 3. What must be exact, and how it is verified

Three levels, each with its own reference:

1. **Decoder output, bit-exact.** Reference: the PCM the original CRI library writes into its EE buffers. Take PCSX2 RAM
   captures (fnstat-style, at the ADXT server step) while known music and voices play, and compare our decode of the same ADX
   bytes sample for sample. Also a self-test set from the disc's own ADX files: decode every file, check loop points and
   lengths against the headers. A mismatch is a decoder bug, never "close enough".
2. **Game-visible status, exact.** `ADXT_GetStat` transitions and `ADXT_GetTime` values decide game flow. Reference: a PCSX2
   capture of the call sequence and return values on a scripted route (attract demo, a win quote) compared with the port's
   on the same route. In the port these values come from the mixer's sample counter advanced per frame, never from the host
   audio device, so runs stay deterministic (portdet.sh must still pass with audio on). Any status that depends on IOP timing
   (start latency) is modelled as a fixed frame count measured in PCSX2 and recorded with its evidence.
3. **Mixed output, within tolerance.** Reference: PCSX2's audio dump (WAV) of a scripted route. Align by cross-correlation,
   then compare per-segment loudness and pan (volume/pan conversion errors show here), and listen to the differences. Exact
   samples are not expected at this level (PCSX2's own SPU2 resampling and timing); reverb only if enabled.

Audio work never changes the matched build: all of it is port/ code. The game's `snd_*` attempts still go through mipsdiff
as before.

## 4. Licence constraints on reference decoders

- **CRI's library** (in the game ELF): proprietary. Not decompiled into the repo and not copied; the port reimplements the API.
  Its behaviour is the reference via PCSX2 captures (level 1).
- **PCSX2** (GPL-3): behaviour reference only (its SPU2, reverb and audio dump), as for the GS renderer in M1: no code or tables
  copied or ported.
- **3SX** (AGPL): its ADX decoder and SPU2 model were read for the format; reference only (PRIOR-ART.md section 6).
- **FFmpeg's ADX decoder** (LGPL-2.1+) and **vgmstream** (permissive, ISC-style; confirm the exact terms before relying on
  it): may be *used as external test oracles* (run on the disc files, outputs compared, nothing vendored). No code from either
  goes into port/ without a separate decision; our decoder is written from the format description.
- Format documentation (public write-ups of the ADX header and ADPCM): fine to follow; cite in comments by description, not
  by copying text.
- Captures: PCSX2 audio dumps and RAM captures contain game audio and memory; they stay under build/, never in git (same rule
  as GS dumps). Argument logs of CRI calls (values only) may be tracked in config/ like the mipsdiff arglogs.

## 5. Order of work (proposed)

1. Step 0 census (section 1), written into this file.
2. Decoder + self-test on the disc's ADX files (oracle: FFmpeg/vgmstream run externally).
3. ADXT/ADXF state machine with deterministic status timing; the game runs with sound "playing" silently and the same flow.
4. Mixer + SDL3 output; volume/pan conversion.
5. PCSX2 captures (user, steps listed when ready): RAM at the ADXT server step during a known track and a voice, the CRI call
   log of a scripted route, and a WAV dump of the same route. Then levels 1-3.
6. Reverb only if level 3 shows it matters.

Needed from the user later: the PCSX2 captures of step 5 (exact steps then); a listening pass on the port.
