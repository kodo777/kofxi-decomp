/* Actor (fighter) object: the work area of the Actor tasks (task_create(..., 0x60C, ...) in bullet_create / fx_createEffectTask; their task
 * functions get it as task->work, the per-state entry handlers actor_enterState20000002..actor_enterState44000 as `((int *)task)[4]`). sizeof 0x60C (likely:
 * the work size, and the highest access is the word at 0x608).
 * Members: the named ones from earlier passes (confirmed/likely/guess as noted), plus one member per offset that the Actor census
 * (docs/ACTOR-CENSUS.md, scripts/actorcensus.py) saw accessed: type from the access width and load signedness, name = type letter +
 * offset (c signed char, b unsigned char, s short, h unsigned short, i int, f float). Each census comment gives the number of functions
 * and how many of them were seeded from src/; "census-uncertain" = seen only in functions reached by propagation through calls.
 * 0x100..0x1FF: no direct access found (indexed addressing is not traced yet): kept as an opaque array. */
#ifndef ACTOR_H
#define ACTOR_H

typedef struct Actor {
    short          posX;      /* 0x000 was s000 (confirmed): Integer X position: movement integrates into it and the edge tests compare it with the stage and camera left/right margins. | 11 fns, 1 seeded */
    short          posY;      /* 0x002 was s002 (confirmed): Integer Y position: movement integrates into it and the edge tests compare it with the top and bottom margins. | 16 fns, 8 seeded */
    float          drawDepth;      /* 0x004 was f004 (guess): Float lowered by 0.001 per frame by the ghost tasks, apparently to order the afterimage in drawing. | 4 fns, 4 seeded */
    unsigned char  b008;      /* 0x008 (guess): depth layer passed to gfx_nextObjDepth with id (= 9 or 10 by the effect spawners 0x15A2B0/0x15B250). | 2 fns */
    char           pad009[0x00a - 0x009];
    unsigned short prevPosX;      /* 0x00A was h00a (likely): actor_updatePosition saves posX here before stepping the movement vector. | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    unsigned short prevPosY;      /* 0x00C was h00c (likely): actor_updatePosition saves posY here before stepping the movement vector. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned short movedPosX;      /* 0x00E was h00e (guess): Copy of posX taken right after the movement step in actor_updatePosition; also rewritten after the camera offset. | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    unsigned short movedPosY;      /* 0x010 was h010 (guess): Copy of posY taken right after the movement step in actor_updatePosition. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned short anchorPosX;      /* 0x012 was h012 (guess): Copy of posX that is held when bit 0x80 of the byte at 0x287 is set. | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    unsigned short anchorPosY;      /* 0x014 was h014 (guess): Copy of posY that is held when bit 0x40 of the byte at 0x287 is set. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad016[0x018 - 0x016];
    int            velX;       /* 0x018 was s18 (confirmed): 16.16 X velocity added (doubled, signed by facing) to the position by actor_stepMoveVector. | lw; sign gives the facing-like result 1/2 of actor_getHorizontalMoveIndex when no state bit decides (confirmed int, meaning guess) */
    int            velY;      /* 0x01C was i01c (confirmed): 16.16 Y velocity added to the Y position by actor_stepMoveVector; its sign gates the top and bottom edge tests. | 5 fns, census-uncertain (only propagated functions) */
    int            accelX;      /* 0x020 was i020 (confirmed): Added to the X velocity each step by actor_stepMoveVector. | 1 fn, census-uncertain (only propagated functions) */
    int            accelY;      /* 0x024 was i024 (confirmed): Added to the Y velocity each step by actor_stepMoveVector. | 2 fns, census-uncertain (only propagated functions) */
    int            stepX;      /* 0x028 was i028 (likely): One-shot whole-pixel X displacement, applied (doubled, signed by facing) and then zeroed by actor_stepMoveVector. | 1 fn, census-uncertain (only propagated functions) */
    int            stepY;      /* 0x02C was i02c (likely): One-shot whole-pixel Y displacement, applied and then zeroed by actor_stepMoveVector. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  moveFlagsX;      /* 0x030 was b030 (likely): X movement mode bits in actor_stepMoveVector: 0x10 swing, 2 friction, 1 acceleration. | 2 fns, census-uncertain (only propagated functions) */
    unsigned char  moveFlagsY;      /* 0x031 was b031 (likely): Y movement mode bits in actor_stepMoveVector: 0x10 swing, 2 friction, 1 acceleration. | 2 fns, census-uncertain (only propagated functions) */
    char           pad032[0x034 - 0x032];
    int            frictionX;      /* 0x034 was i034 (likely): Fixed-point factor the X velocity is multiplied by when X move flag bit 2 is set. | 1 fn, census-uncertain (only propagated functions) */
    int            frictionY;      /* 0x038 was i038 (likely): Fixed-point factor the Y velocity is multiplied by when Y move flag bit 2 is set. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short activePosX;      /* 0x03C was h03c (guess): Copy of posX updated only while the X acceleration or friction move flags are set (also rewritten after the camera offset). | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    unsigned short activePosY;      /* 0x03E was h03e (likely): actor_updatePosition copies posY here only while the Y acceleration or friction move flags are set, mirroring activePosX. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad040[0x048 - 0x040];
    int            posFracX;      /* 0x048 was i048 (confirmed): actor_stepMoveVector combines it as the low 16 bits with posX and stores the remainder back; bullet_placeAtOwner zeroes it when setting posX. | 2 fns, census-uncertain (only propagated functions) */
    int            posFracY;      /* 0x04C was i04c (confirmed): actor_stepMoveVector combines it as the low 16 bits with posY and stores the remainder back; bullet_placeAtOwner zeroes it when setting posY. | 2 fns, census-uncertain (only propagated functions) */
    int            i050;      /* 0x050 1 fn, census-uncertain (only propagated functions) */
    int            i054;      /* 0x054 1 fn, census-uncertain (only propagated functions) */
    short          swingRangeX;      /* 0x058 was s058 (likely): In X swing mode its magnitude bounds swingOffsetX and its sign, flipped at the bound, gives the swing direction. | 1 fn, census-uncertain (only propagated functions) */
    short          swingRangeY;      /* 0x05A was s05a (likely): In Y swing mode its magnitude bounds swingOffsetY and its sign, flipped at the bound, gives the swing direction. | 1 fn, census-uncertain (only propagated functions) */
    int            swingOffsetX;      /* 0x05C was i05c (likely): Accumulates the signed X velocity in swing mode and is compared against the X swing range to reverse direction. | 1 fn, census-uncertain (only propagated functions) */
    int            swingOffsetY;      /* 0x060 was i060 (likely): Accumulates the signed Y velocity in swing mode and is compared against the Y swing range to reverse direction. | 1 fn, census-uncertain (only propagated functions) */
    char           pad064[0x068 - 0x064];
    int            extraValue;      /* 0x068 was i068 (guess): A third fixed-point value that actor_stepMoveVector either scales by i074 or advances by i06c each step; what it drives is unknown. | 1 fn, census-uncertain (only propagated functions) */
    int            extraDelta;      /* 0x06C was i06c (guess): Added to the value at 0x068 each step by actor_stepMoveVector when the byte at 0x070 is zero. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  useExtraFactor;      /* 0x070 was b070 (guess): Nonzero makes actor_stepMoveVector multiply the value at 0x068 by the factor at 0x074 instead of adding the delta at 0x06C. | 1 fn, census-uncertain (only propagated functions) */
    char           pad071[0x074 - 0x071];
    int            extraFactor;      /* 0x074 was i074 (guess): Fixed-point factor applied to the value at 0x068 when the byte at 0x070 is nonzero. | 1 fn, census-uncertain (only propagated functions) */
    char           pad078[0x08c - 0x078];
    unsigned char  flipFlags;       /* 0x08C was b8c (likely): Mask 2 mirrors X (facing, toggled on turn-around) and mask 1 mirrors Y in bullet_placeAtOwner and the movement step. | lbu/sb; |= 0x3C by actor_enterStateC000/actor_enterState20000SideRefill, ^= 2 by actor_turnAround (confirmed u8, meaning unknown) */
    char           pad08d[0x090 - 0x08d];
    float          scaleX;      /* 0x090 was f090 (guess): Float multiplied into an X distance limit before comparing it with the distance to the opponent. | 2 fns, census-uncertain (only propagated functions) */
    char           pad094[0x0dc - 0x094];
    unsigned int   id;        /* 0x0DC lw; actor_getOpponentSide maps (id & 0xC) >> 2 through side_getOpponentIndex to the g_sides index (type confirmed, meaning likely) */
    char           pad0e0[0x0ea - 0x0e0];
    unsigned short charId;       /* 0x0EA was hea (likely): Used as the character index for the script base, animation scripts and character battle tables. | lhu; first argument of actor_loadJumpVelocity in the state entries (confirmed u16, meaning unknown) */
    unsigned short animId;      /* 0x0EC was h0ec (likely): bullet_startPendingAnim installs the pending id here and it indexes the current animation's frame attributes. | 4 fns, 1 seeded */
    unsigned short prevAnimId;      /* 0x0EE was h0ee (likely): bullet_startPendingAnim saves the old animation id here before installing the new one. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pendingAnimId;      /* 0x0F0 was h0f0 (confirmed): Holds the animation id that bullet_startPendingAnim consumes and then resets to 0xFFFF. | 5 fns, 2 seeded */
    unsigned short jumpAnimId;      /* 0x0F2 was h0f2 (likely): actor_requestScriptJump stores a target here that the control task later moves into the pending animation id, with 0xFFFF meaning none. | 8 fns, 2 seeded */
    unsigned short queuedMoveId;      /* 0x0F4 was h0f4 (likely): Move id queued by actor_updatePartner while the side flags 0x2020 are set, returned and reset to 0xFFFF by actor_takeQueuedMoveF4 (and with the other animation requests on state reset). | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    unsigned char  b0f6;      /* 0x0F6 (guess): = 14 with jumpAnimId = 173 when actor_updateBranchScriptTask's countdown ends. | 1 fn */
    unsigned char  animScriptSet;      /* 0x0F7 was b0f7 (likely): Selector passed with charId to the anim script, sub-script and attribute-type lookups; a script command sets it. | 6 fns, 1 seeded */
    char           pad0f8[0x100 - 0x0f8];
    unsigned char  unk100[0x100];  /* 0x100..0x1FF unknown: array or sub-object, only indexed accesses (not traced) */
    unsigned char *subScriptPtr;      /* 0x200 was i200 (confirmed): actor_setAnimSubScript points it at the sub-script entry and actor_stepAnimSubScript advances it as a byte cursor. | 2 fns, census-uncertain (only propagated functions) */
    unsigned char  subScriptValue;      /* 0x204 was b204 (likely): Holds the byte last read from the sub-script, which computer-player code range-tests; actor_updateLinkedPairs also writes it directly. | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    char           pad205[0x20c - 0x205];
    short          comOpTimer;      /* 0x20C was s20c (likely): Computer-player input code loads it with 6, and com_checkJumpOpDone treats zero as the op timer having expired. | lh; == 0 starts the counter b260 in com_checkJumpOpDone (confirmed short) */
    char           pad20e[0x214 - 0x20e];
    int            comOpFirstStep;      /* 0x214 was i214 (guess): Set to 1 when a computer-player op finishes or a script is reset; input ops act while it is nonzero and then clear it. | sw 1 by com_checkJumpOpDone (confirmed int, meaning unknown) */
    char           pad218[0x25b - 0x218];
    unsigned char  comScriptClass;      /* 0x25B (likely): com_pickClassScript keeps the script class it picked, 0x40 rising, 0x80 falling. | 1 fn */
    char           pad25c[0x25d - 0x25c];
    unsigned char  comShiftTargetId;      /* 0x25D was b25d (likely): com_doShiftChange matches it against the side's member ids to choose which partner to switch to. | 1 fn, 1 seeded */
    char           pad25e[0x260 - 0x25e];
    unsigned char  comOpExpireCount;      /* 0x260 was b260 (likely): com_checkJumpOpDone counts op timer expiries here up to 4 and resets it when the op completes. | counter 0..4, reset to 0 by com_checkJumpOpDone (confirmed u8) */
    char           pad261[0x264 - 0x261];
    unsigned char  jumpStartCount;      /* 0x264 was b264 (guess): Cleared on entering the jump states 0x20/0x20000020/0x40000020 and incremented by actor_checkJumpStart when the jump startup animation ends. | sb 0 at the end of some state entries (confirmed u8, meaning unknown) */
    char           pad265[0x266 - 0x265];
    unsigned short effectTimer;      /* 0x266 was h266 (likely): Effect script ops set and count down this wait timer, and an afterimage task destroys itself when it reaches zero. | 4 fns, 4 seeded */
    char           pad268[0x270 - 0x268];
    unsigned int   flags270;  /* 0x270 &= 0x600 by every state entry (confirmed u32, meaning unknown) */
    unsigned short spriteAnimId;      /* 0x274 was h274 (guess): aft_ghostTrailTask compares it with the recorded history value and requests that sprite anim when they differ. | 1 fn, 1 seeded */
    unsigned short animCtrlFlags;      /* 0x276 was h276 (likely): Frame control word of the anim work: decoded from the script, with loop/end bits 0xC000 and a 0x80 bit set when the last frame expires. | 1 fn, census-uncertain (only propagated functions) */
    char           pad278[0x27a - 0x278];
    unsigned char  animFrameIndex;      /* 0x27A was b27a (likely): actor_tickAnimScript increments it on each new frame and zeroes it after a frame carrying a loop or end marker. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  animLoopCount;      /* 0x27B was b27b (likely): Incremented each time a loop or end marker frame is passed, and a script command jumps once it reaches a given count. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  animFrameTimer;      /* 0x27C was b27c (confirmed): actor_tickAnimScript advances it each tick and decodes the next frame when it reaches the duration at 0x27D. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  animFrameDuration;      /* 0x27D was b27d (confirmed): Loaded from the frame record's first byte and compared with the frame timer. | 1 fn, census-uncertain (only propagated functions) */
    char           pad27e[0x280 - 0x27e];
    unsigned char  attackHeightFlags;    /* 0x280 was activationFlags (likely): the attack's height bits, 0x80 low (beats a standing guard, contact type 0x1C) and 0x40 overhead (beats a crouching guard, 0x1D); actor_guardHolds, actor_resolveGuardContact. | 2 fns, census-uncertain (only propagated functions) */
    unsigned char  animFrameBits;      /* 0x281 was b281 (likely): Flag byte decoded from the frame record; its bits control facing flip, sub-script stepping, script jumps and move sealing. | 3 fns, census-uncertain (only propagated functions) */
    unsigned char  cancelAllowBits;      /* 0x282 was b282 (likely): Frame record byte with one bit per move attribute class that lets actor_isMoveSealed permit that class. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  b283;      /* 0x283 1 fn, census-uncertain (only propagated functions) */
    char           pad284[0x285 - 0x284];
    unsigned char  boxEnableBits;      /* 0x285 was b285 (likely): Frame record byte whose low 6 bits actor_decodeAnimFrame copies into the box flag byte at 0x39E, with bit 0x10 forced while a box override is applied. | 1 fn, census-uncertain (only propagated functions) */
    char           pad286[0x287 - 0x286];
    unsigned char  frameActionBits;      /* 0x287 was b287 (guess): Frame record byte whose bits gate per-frame actions: bit 8 allows a member shift and bits 0x80/0x40 hold the anchor position. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short pendingBoxId;      /* 0x288 was h288 (likely): actor_tickAnimScript loads the battle table box entry with this index into the fifth box and resets it to 0xFFFF. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  prevFrameFlags;      /* 0x28A was b28a (likely): actor_tickAnimScript keeps the last value of frame byte 0x283 here to detect a change of its bit 0x20. | 2 fns, census-uncertain (only propagated functions) */
    char           pad28b[0x2ae - 0x28b];
    unsigned char  part0AttrBits;      /* 0x2AE was b2ae (guess): Attribute byte of the first 40-byte sprite part record, decoded from the frame script and cleared by the ghost tasks. | sign unknown, 4 fns, 4 seeded */
    char           pad2af[0x2b8 - 0x2af];
    unsigned char  part0Alpha;      /* 0x2B8 was b2b8 (guess): Byte of the first sprite part that aft_ghostFadeTask lowers by 15 per frame, apparently fading it out. | 1 fn, 1 seeded */
    char           pad2b9[0x2d6 - 0x2b9];
    unsigned char  part1AttrBits;      /* 0x2D6 was b2d6 (guess): Attribute byte of the second sprite part record, decoded from the frame script and cleared by the ghost tasks. | sign unknown, 4 fns, 4 seeded */
    char           pad2d7[0x2e0 - 0x2d7];
    unsigned char  part1Alpha;      /* 0x2E0 was b2e0 (guess): Byte of the second sprite part that aft_ghostFadeTask lowers by 15 per frame, apparently fading it out. | 1 fn, 1 seeded */
    char           pad2e1[0x2fe - 0x2e1];
    unsigned char  part2AttrBits;      /* 0x2FE was b2fe (guess): Attribute byte of the third sprite part record, decoded from the frame script and cleared by the ghost tasks. | sign unknown, 4 fns, 4 seeded */
    char           pad2ff[0x308 - 0x2ff];
    unsigned char  part2Alpha;      /* 0x308 was b308 (guess): Byte of the third sprite part that aft_ghostFadeTask lowers by 15 per frame, apparently fading it out. | 1 fn, 1 seeded */
    char           pad309[0x33c - 0x309];
    short          box4OffsetX;      /* 0x33C was s33c (likely): X offset (script byte times 2) of the fifth 10-byte collision box record. | 1 fn, census-uncertain (only propagated functions) */
    short          box4OffsetY;      /* 0x33E was s33e (likely): Y offset (script byte times 2) of the fifth 10-byte collision box record. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  box4Type;      /* 0x340 was b340 (guess): First byte of the box entry, stored at record offset 4 like the type field of the script boxes. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned char  box4Flags;      /* 0x341 was b341 (guess): Record offset 5 of the fifth box, cleared whenever an entry is loaded. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned char  box4Attr;      /* 0x342 was b342 (guess): Low byte of the first box entry word, stored at record offset 6. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned char  box4Width;      /* 0x343 was b343 (guess): High byte of the box entry size word, apparently the box width. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned char  box4Height;      /* 0x344 was b344 (guess): Low byte of the box entry size word, apparently the box height. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    signed char    box4OverrideId;      /* 0x345 was c345 (likely): Holds the index of the battle table entry loaded into the fifth box; values 0..3 are checked to clear the override bit. | 1 fn, census-uncertain (only propagated functions) */
    char           pad346[0x35c - 0x346];
    unsigned char  dealtContactRequest;      /* 0x35C was b35c (likely): Set from the contact record on the actor that made the contact; bullet_handleContact processes it when it is 1. | 2 fns, census-uncertain (only propagated functions) */
    unsigned char  dealtContactKind;      /* 0x35D was b35d (guess): Second byte of the same request, used by bullet_handleContact as the contact type passed to actor_guardHolds. | 2 fns, census-uncertain (only propagated functions) */
    char           pad35e[0x35f - 0x35e];
    unsigned char  dealtContactParam;      /* 0x35F was b35f (guess): Fourth byte of the dealt contact request, copied from the second box byte in the catch record and cleared with the request. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad360[0x364 - 0x360];
    int            dealtContactTarget;      /* 0x364 was i364 (likely): Other actor of the dealt contact request; bullet_handleContact and actor_checkContactType2 store it as the contact object. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  dealtContactAttackId;      /* 0x368 was b368 (guess): actor_applyAttackEntry takes this byte (minus 0x70 in the bullet handlers) as the attack entry index. | 1 fn, census-uncertain (only propagated functions) */
    char           pad369[0x36c - 0x369];
    unsigned char  takenContactRequest;      /* 0x36C was b36c (likely): Request byte of the second contact group, tested for 1 or 2 by the contact handlers and cleared after use. | 2 fns, census-uncertain (only propagated functions) */
    unsigned char  takenContactKind;      /* 0x36D was b36d (likely): Second byte of the received request, passed to actor_applyHitEntry as the hit entry index. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad36e[0x36f - 0x36e];
    unsigned char  takenContactParam;      /* 0x36F was b36f (guess): Fourth byte of the received request, parallel to the fourth byte of the dealt request and cleared with it. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad370[0x374 - 0x370];
    int            takenContactSource;      /* 0x374 was i374 (likely): Other actor of the received request; the handlers store it as the contact object and credit it the hit bonus. | 1 fn, census-uncertain (only propagated functions) */
    char           pad378[0x37c - 0x378];
    short          s37c; /* 0x37C (struct pilot 2026-12-25): lh, argument of fx_runCommand in actor_checkKoDizzyGuardCrush; meaning unknown */
    short          s37e; /* 0x37E (struct pilot 2026-12-25): lh, argument of fx_runCommand in actor_checkKoDizzyGuardCrush; meaning unknown */
    char           pad380[0x381 - 0x380];
    unsigned char  b381; /* 0x381 (struct pilot 2026-12-25): lbu, argument of fx_runCommand in actor_checkKoDizzyGuardCrush; meaning unknown */
    char           pad382[0x39a - 0x382];
    short          hitCheckTimer;      /* 0x39A was s39a (likely): Countdown ticked by actor_tickHitCheckTimer and used by the attack box check. | 6 fns, 4 seeded */
    short          catchCheckTimer;      /* 0x39C was s39c (likely): Countdown ticked by actor_tickCatchCheckTimer and used by the catch box check. | 6 fns, 4 seeded */
    unsigned char  boxActiveBits;      /* 0x39E was b39e (likely): Box bits decoded from each animation frame, ANDed with the mask at 0x39F to decide which box checks run. | 2 fns, census-uncertain (only propagated functions) */
    unsigned char  boxArmedMask;      /* 0x39F was b39f (guess): Mask ANDed with the frame's box bits; its low six bits are set again when a new animation starts. | 3 fns, census-uncertain (only propagated functions) */
    char           pad3a0[0x3a1 - 0x3a0];
    unsigned char  boxModeBits;      /* 0x3A1 was b3a1 (guess): Frame-decoded bit pairs; bits 2-3 select the handler run by actor_runBoxMaskHandlerBits23. | 1 fn, census-uncertain (only propagated functions) */
    char           pad3a2[0x3a4 - 0x3a2];
    unsigned short collisionFlags;      /* 0x3A4 was h3a4 (guess): Bit word reset with the hit work; mask 0x38 disables push and box handlers set or clear its other bits. | lhu/sh; |= 0x80 by actor_enterStateC000 (confirmed u16, meaning unknown) */
    char           pad3a6[0x3df - 0x3a6];
    unsigned char  b3df;      /* 0x3DF 1 fn, census-uncertain (only propagated functions) */
    char           pad3e0[0x3e9 - 0x3e0];
    unsigned char  childSignalBits;      /* 0x3E9 was b3e9 (guess): Cleared each script step on fighters and ORed into the owner's byte by child objects. | 1 fn, 1 seeded */
    char           pad3ea[0x3ec - 0x3ea];
    unsigned char  moveAttrType;      /* 0x3EC was b3ec (confirmed): Stores the actor_getAnimAttrType result (0x00 to 0x60) of the started move, used to class contacts and hit bonuses. | 3 fns, census-uncertain (only propagated functions) */
    char           pad3ed[0x3f0 - 0x3ed];
    int            spawnArgX;      /* 0x3F0 was i3f0 (guess): Effect and bullet creation store a sign-extended position argument here; branch state reset clears it. | 1 fn, census-uncertain (only propagated functions) */
    int            spawnArgY;      /* 0x3F4 was i3f4 (guess): Effect creation stores the second sign-extended position argument here, next to the one at 0x3F0. | 1 fn, census-uncertain (only propagated functions) */
    int            cmdScriptPtr;      /* 0x3F8 was i3f8 (likely): Pointer to the command script opcodes that FUN_00141cf0 executes each frame. | 4 fns, 1 seeded */
    int            cmdScriptNextPtr;      /* 0x3FC was i3fc (likely): Script pointer that bullet_requestStepAdvance copies into the executing pointer at 0x3F8. | 4 fns, 1 seeded */
    unsigned short scriptFrameCount;      /* 0x400 was h400 (confirmed): Frame counter incremented each command script run, cleared by bullet_cmdResetFrameCount and tested by the frame-count jump. | 2 fns, 1 seeded */
    unsigned short randomWaitFrames;      /* 0x402 was h402 (likely): Random frame count picked by bullet_cmdJumpAfterRandomFrames and compared with the script frame counter. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned short stepFrameCount;      /* 0x404 was h404 (likely): Counter cleared on each step advance, incremented per script run and used for periodic commands. | 3 fns, 1 seeded */
    unsigned short scriptVar0;      /* 0x406 was h406 (likely): Element 0 of the script variable halfword array written by bullet_cmdSetVar and bullet_cmdSetVarRandom. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned short scriptVar1;      /* 0x408 was h408 (likely): Element 1 of the script variable halfword array starting at 0x406. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned short scriptVar2;      /* 0x40A was h40a (likely): Element 2 of the script variable halfword array starting at 0x406. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    unsigned short scriptVar3;      /* 0x40C was h40c (likely): Element 3 of the script variable halfword array starting at 0x406. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad40e[0x410 - 0x40e];
    int            branchFlags;      /* 0x410 was i410 (likely): Conditional branch bits: low bits arm each condition, bits 17 and up request a step advance when its target is 0xFFFF. | 5 fns, 1 seeded */
    unsigned short branchJumpId01;      /* 0x414 was h414 (likely): Jump target of conditional branch bit 0x01. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short branchJumpId02;      /* 0x416 was h416 (likely): Jump target of conditional branch bit 0x02. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short branchJumpId04;      /* 0x418 was h418 (likely): Jump target of conditional branch bit 0x04. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short branchJumpId08;      /* 0x41A was h41a (likely): Jump target of conditional branch bit 0x08. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short ownerJumpId10;      /* 0x41C was h41c (likely): Jump target of owner-conditional branch bit 0x10. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short ownerJumpId20;      /* 0x41E was h41e (likely): Jump target of owner-conditional branch bit 0x20. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short ownerJumpId40;      /* 0x420 was h420 (likely): Jump target of owner-conditional branch bit 0x40. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short ownerJumpId80;      /* 0x422 was h422 (likely): Jump target of owner-conditional branch bit 0x80. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short branchJumpId100;      /* 0x424 was h424 (likely): Jump target of conditional branch bit 0x100. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short branchJumpId200;      /* 0x426 was h426 (likely): Jump target of conditional branch bit 0x200. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short branchJumpId400;      /* 0x428 was h428 (likely): Jump target of conditional branch bit 0x400. | 1 fn, census-uncertain (only propagated functions) */
    char           pad42a[0x42e - 0x42a];
    unsigned short outcodeIgnoreMask;      /* 0x42E was h42e (guess): Mask set by a script command; outcode bits not covered by it end the script run early in bullet_stepAndDraw. | 3 fns, census-uncertain (only propagated functions) */
    short          rangeOffsetX;      /* 0x430 was s430 (likely): X value that bullet_stepAndDraw accumulates (posX - s434 base) and bullet_cmdJumpIfOffsetInRange compares with a scaled limit. | 3 fns, census-uncertain (only propagated functions) */
    short          rangeOffsetY;      /* 0x432 was s432 (likely): Y value that bullet_stepAndDraw accumulates (posY - base) and bullet_cmdJumpIfOffsetInRange compares with a scaled limit. | 3 fns, census-uncertain (only propagated functions) */
    short          rangeBaseX;      /* 0x434 was s434 (guess): Subtracted from posX before adding to the X range value; zeroed together with it. | 3 fns, census-uncertain (only propagated functions) */
    short          rangeBaseY;      /* 0x436 was s436 (guess): Subtracted from posY before adding to the Y range value; zeroed together with it. | 3 fns, census-uncertain (only propagated functions) */
    unsigned char  scriptCtrlFlags;      /* 0x438 was b438 (likely): Bit byte for script execution: step-advance request (2), jump-to-end request (4), outcode results (8, 0x10), script-ran (0x20). | 6 fns, 1 seeded */
    char           pad439[0x43a - 0x439];
    unsigned short outcodeBits;      /* 0x43A was h43a (confirmed): Holds the stage/camera outcode bits returned by bullet_updateOutcode, tested against outcodeIgnoreMask. | 2 fns, census-uncertain (only propagated functions) */
    unsigned short topEdgeJumpId;      /* 0x43C was h43c (confirmed): Jump target taken when bullet_isPastTopEdge passes for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short topEdgeUseStage;      /* 0x43E was h43e (confirmed): Argument of bullet_isPastTopEdge selecting stage margins (nonzero) over camera margins. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short topEdgeMargin;      /* 0x440 was h440 (confirmed): Margin distance argument of bullet_isPastTopEdge for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short bottomEdgeJumpId;      /* 0x442 was h442 (confirmed): Jump target taken when bullet_isPastBottomEdge passes for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short bottomEdgeUseStage;      /* 0x444 was h444 (confirmed): Argument of bullet_isPastBottomEdge selecting stage margins (nonzero) over camera margins. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short bottomEdgeMargin;      /* 0x446 was h446 (confirmed): Margin distance argument of bullet_isPastBottomEdge for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short backEdgeJumpId;      /* 0x448 was h448 (confirmed): Jump target taken when bullet_isPastBackEdge passes for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short backEdgeUseStage;      /* 0x44A was h44a (confirmed): Argument of bullet_isPastBackEdge selecting stage margins (nonzero) over camera margins. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short backEdgeMargin;      /* 0x44C was h44c (confirmed): Margin distance argument of bullet_isPastBackEdge for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short frontEdgeJumpId;      /* 0x44E was h44e (confirmed): Jump target taken when bullet_isPastFrontEdge passes for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short frontEdgeUseStage;      /* 0x450 was h450 (confirmed): Argument of bullet_isPastFrontEdge selecting stage margins (nonzero) over camera margins. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short frontEdgeMargin;      /* 0x452 was h452 (confirmed): Margin distance argument of bullet_isPastFrontEdge for this actor. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointTopJumpId;      /* 0x454 was h454 (confirmed): Jump target taken when the side point actor passes bullet_isPastTopEdge. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointTopUseStage;      /* 0x456 was h456 (confirmed): Stage-versus-camera selector of the point actor top edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointTopMargin;      /* 0x458 was h458 (confirmed): Margin argument of the point actor's bullet_isPastTopEdge test in actor_checkFlagBranches. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointBottomJumpId;      /* 0x45A was h45a (confirmed): Jump target returned when the side point actor passes bullet_isPastBottomEdge. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointBottomUseStage;      /* 0x45C was h45c (confirmed): Stage-versus-camera selector argument of the point actor bottom edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointBottomMargin;      /* 0x45E was h45e (confirmed): Margin argument of the point actor bottom edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointBackJumpId;      /* 0x460 was h460 (confirmed): Jump target returned when the side point actor passes bullet_isPastBackEdge. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointBackUseStage;      /* 0x462 was h462 (confirmed): Stage-versus-camera selector argument of the point actor back edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointBackMargin;      /* 0x464 was h464 (confirmed): Margin argument of the point actor back edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointFrontJumpId;      /* 0x466 was h466 (confirmed): Jump target returned when the side point actor passes bullet_isPastFrontEdge. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointFrontUseStage;      /* 0x468 was h468 (confirmed): Stage-versus-camera selector argument of the point actor front edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short pointFrontMargin;      /* 0x46A was h46a (confirmed): Margin argument of the point actor front edge test. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short edgeBranchFlags;      /* 0x46C was h46c (confirmed): Low byte arms the eight edge tests and bits 0x100..0x8000 record those that passed with target 0xFFFF. | 5 fns, 1 seeded; also accessed as 1,2 bytes */
    char           pad46e[0x470 - 0x46e];
    int            condBranchFlags;      /* 0x470 was i470 (likely): Bit 1 and bit 2 arm the two opponent-relative conditional branches tested by actor_checkFlagBranches. | 3 fns, 1 seeded */
    int            condAdvanceFlags;      /* 0x474 was i474 (likely): Bits 1/2 are set when an armed condition passes with target 0xFFFF, and bullet_applyFlagBranches then advances the step. | 4 fns, 1 seeded */
    int            oppBranchArgs;      /* 0x478 was i478 (likely): Script argument pointer stored by the command at 0x143C60 and read for conditional branch 1 (opponent X position test). | 2 fns, census-uncertain (only propagated functions) */
    int            oppOffsetBranchArgs;      /* 0x47C was i47c (confirmed): Script argument pointer stored by bullet_cmdSetOpponentOffsetBranchX and passed to actor_isPastOpponentOffsetX. | 2 fns, census-uncertain (only propagated functions) */
    char           pad480[0x482 - 0x480];
    unsigned short subScriptId;      /* 0x482 was h482 (likely): Taken from the anim script entry of the current frame and passed to actor_getMoveScript to select the sub script. | 1 fn, 1 seeded */
    char           pad484[0x48c - 0x484];
    unsigned int   state;     /* 0x48C state bit word: each state entry masks it and sets its own bit(s); tested by actor_isTurnMoveBlocked etc. (confirmed u32, meaning likely) */
    unsigned int   flags490;  /* 0x490 bits 3 / 0x2000 block state changes in actor_isWallJumpBlocked, actor_checkMove8 (confirmed u32, meaning unknown) */
    unsigned int   flags494;  /* 0x494 bits 0x200 / 0x08000400 block state changes in actor_checkMove4FlagGuard, actor_isWallJumpBlocked (confirmed u32, meaning unknown) */
    unsigned int   flags498;  /* 0x498 |= 0x10000000 by actor_enterStateFlag10000000 (confirmed u32, meaning unknown) */
    int            restrictFlags;      /* 0x49C was i49c (likely): Bits disable move attribute classes, character shifting, stock gains and gauge changes. | 8 fns, census-uncertain (only propagated functions) */
    unsigned int   guardCancelFlags;      /* 0x4A0 was w4a0 (likely): Low five bits are guard cancel requests consumed by actor_tryGuardCancelCommands; bit 0x20 is also used elsewhere. | low 5 bits tested by actor_canRequestGuardCancel (confirmed u32, meaning unknown) */
    unsigned char  abilityFlags;      /* 0x4A4 was b4a4 (likely): Loaded from a per-character battle table; bit 0x40 permits air jumps and bit 0x80 wall jumps. | bits 0x80 / 0x40 tested by actor_isWallJumpBlocked / actor_isAirJumpBlocked (confirmed u8) */
    char           pad4a5[0x4ba - 0x4a5];
    unsigned short gaugeLockTimer;      /* 0x4BA was h4ba (confirmed): Counted down by actor_tickGaugeLockTimer, which keeps the gauge lock flag set while it runs. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    short          s4bc; /* 0x4BC (struct pilot 2026-12-25): cleared (sh zero) in actor_checkKoDizzyGuardCrush; meaning unknown */
    char           pad4be[0x4c4 - 0x4be];
    short          s4c4; /* 0x4C4 (struct pilot 2026-12-25): cleared (sh zero) in actor_checkKoDizzyGuardCrush; meaning unknown */
    char           pad4c6[0x4d4 - 0x4c6];
    short          s4d4;      /* 0x4D4 14 fns, 14 seeded */
    char           pad4d6[0x4da - 0x4d6];
    short          stockGain0;      /* 0x4DA was s4da (likely): Pending gauge change that actor_applyPendingStockGains adds into the first side stock gauge and clears; attacks add to it and command costs subtract from it. | 2 fns, 1 seeded */
    char           pad4dc[0x4e0 - 0x4dc];
    short          stockGain1;      /* 0x4E0 was s4e0 (likely): Pending change for the second side stock gauge (row i=1 in actor_applyPendingStockGains), reduced by the command's second gauge cost. | 1 fn, 1 seeded */
    char           pad4e2[0x4ea - 0x4e2];
    unsigned char  attackLevel;      /* 0x4EA was b4ea (guess): 3-bit value taken from the anim frame attribute, compared across actors for the highest and used to pick hit bonus counters. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad4eb[0x4f0 - 0x4eb];
    unsigned char  koDizzyCrushBits;       /* 0x4F0 was activationReqBits (likely): 0x80 KO (actor_applyHealthDelta), 0x40 dizzy (actor_applyStunDamage), 0x20 guard crush (actor_applyGuardGaugeDamage); handled by actor_checkKoDizzyGuardCrush | 4 fns, 1 seeded */
    signed char    guardCancelTimer1;      /* 0x4F1 was c4f1 (likely): Signed countdown clamped to -1 that clears flags494 0x2000 on expiry; while >= 0 a guard cancel command list is checked. | 1 fn, 1 seeded */
    signed char    guardCancelTimer2;      /* 0x4F2 was c4f2 (likely): Signed countdown clamped to -1 that clears flags494 0x4000 on expiry; while >= 0 a guard cancel command list is checked. | 1 fn, 1 seeded */
    signed char    guardCancelTimer3;      /* 0x4F3 was c4f3 (likely): Signed countdown clamped to -1 that gates a guard cancel command list and the guard animation choice. | 1 fn, 1 seeded */
    char           pad4f4[0x4f6 - 0x4f4];
    short          colorEffectTimer;      /* 0x4F6 was s4f6 (confirmed): Duration set by actor_setColorEffect and counted down by actor_updateColorEffect, which clears the effect on expiry. | 3 fns, 1 seeded */
    unsigned short colorEffectId;      /* 0x4F8 was h4f8 (confirmed): Colour effect code set by actor_setColorEffect and switched on by actor_updateColorEffect. | 3 fns, 1 seeded */
    char           pad4fa[0x4fc - 0x4fa];
    short          t4fc;      /* 0x4FC sh (confirmed short) */
    short          timer;     /* 0x4FE counted down to 0 by actor_tickTimer, set to 60 by actor_enterState04000000 (confirmed short, meaning likely) */
    short          t500;      /* 0x500 sh/lh (confirmed short) */
    short          t502;      /* 0x502 sh (confirmed short) */
    char           pad504[0x507 - 0x504];
    unsigned char  shiftMemberIndex;      /* 0x507 was b507 (likely): Holds side_getShiftMember's result for guard cancel move 0x46; state entries read it as 0/1 and reset it to 0xFF. | 5 fns, 5 seeded */
    char           pad508[0x50c - 0x508];
    short          branchMoveId;      /* 0x50C was s50c (confirmed): Move id (0x120 and up) that actor_startBranchScript uses to select the branch script. | 1 fn, 1 seeded */
    char           pad50e[0x510 - 0x50e];
    short         *branchScriptPtr;      /* 0x510 was i510 (confirmed): Pointer into the branch script, set by actor_startBranchScript and advanced by actor_loadBranchEntry. | 2 fns, 1 seeded */
    unsigned char  branchEndedFlag;      /* 0x514 was b514 (likely): Cleared when a branch script starts and set to 1 once the entry's end bit 0x8000 has been handled. | sign unknown, 1 fn, 1 seeded */
    char           pad515[0x518 - 0x515];
    int            contactActor;      /* 0x518 was i518 (likely): Pointer to the other actor of the current contact, stored by the contact handlers and used for linked pairs. | 3 fns, census-uncertain (only propagated functions) */
    int            linkedHitActor;      /* 0x51C was i51c (guess): Actor pointer stored with i518 on special contacts and passed to actor_applyHitEntry. | 2 fns, census-uncertain (only propagated functions) */
    char           pad520[0x521 - 0x520];
    unsigned char  b521; /* 0x521 (struct pilot 2026-12-25): lbu, compared with 111; 0x520 is passed as an address to the contact-reaction pickers in actor_checkKoDizzyGuardCrush; meaning unknown */
    char           pad522[0x528 - 0x522];
    int            i528; /* 0x528 (struct pilot 2026-12-25): lw, tested for 0 before actor_initDefaultContact in actor_checkKoDizzyGuardCrush; meaning unknown */
    char           pad52c[0x530 - 0x52c];
    unsigned int   contactResultBits;      /* 0x530 was i530 (likely): Bit word of contact outcomes set by the contact handlers and cleared by actor_resetContactState. | 5 fns, 1 seeded */
    unsigned short contactEffectBits;      /* 0x534 was h534 (guess): Flag word from the applied hit entry, passed to actor_recordLinkedPair and cleared on contact reset. | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    char           pad536[0x538 - 0x536];
    unsigned int   branchEntryBits;      /* 0x538 was i538 (confirmed): The two header words of the current branch script entry, decoded as flag bits by actor_loadBranchEntry. | 3 fns, census-uncertain (only propagated functions) */
    unsigned short branchSpriteAnimId;      /* 0x53C was h53c (confirmed): Sprite animation id read from the branch entry and passed to actor_requestSpriteAnim. | 1 fn, census-uncertain (only propagated functions) */
    char           pad53e[0x540 - 0x53e];
    unsigned char  branchCondCount;      /* 0x540 was b540 (confirmed): Number of entries in the first branch callback list, which actor_runBranchCallbacks iterates in its default mode. | sign unknown, 3 fns, 1 seeded */
    char           pad541[0x544 - 0x541];
    int            branchCond[6];      /* 0x544..0x558 were i544..i558 (confirmed): the first branch condition callback list; actor_loadBranchEntry appends with branchCondCount as the index, actor_runBranchCallbacks runs it. */
    unsigned char  branchCondAltCount;      /* 0x55C was b55c (confirmed): Number of entries in the second branch callback list, run by actor_runBranchCallbacks when mode is 1. | sign unknown, 2 fns, census-uncertain (only propagated functions) */
    char           pad55d[0x560 - 0x55d];
    int            branchCondAlt[6];      /* 0x560..0x574 were i560..i574 (confirmed): the second branch condition callback list, indexed by branchCondAltCount (actor_loadBranchEntry). */
    char           pad578[0x57c - 0x578];
    signed char    c57c;      /* 0x57C (guess): countdown of actor_updateBranchScriptTask (branch entry bit 14): blinks while > 0, at 30 flags the first standing team-mate, at 0 starts animation 173. | 1 fn */
    signed char    hitStopValue;      /* 0x57D was c57d (likely): Receives actor_lookupHitStopValue's result on contact; actor_checkCommandList adds 3 to it to set the 0x39A and 0x39C counters. | 1 fn, 1 seeded */
    char           pad57e[0x582 - 0x57e];
    unsigned short dizzyTimer;          /* 0x582 was timedModeTimer (likely): dizzy duration, set to 300 when dizzy (+0x4F0 bit 0x40) starts, 4 less per button press (mash-out), dizzy cleared when it expires. | sign unknown, 1 fn, census-uncertain (only propagated functions) */
    char           pad584[0x59c - 0x584];
    unsigned char  b59c;      /* 0x59C (guess): effect flag bits; 0x15A2B0 tests bit 4 (others set 2, test 8). | 1 fn */
    char           pad59d[0x5a0 - 0x59d];
    int            pendingIssueCode;      /* 0x5A0 was i5a0 (likely): Code stored by fx_cmdSetPendingCode and later passed to FUN_0014e3f0 by fx_issueCodeTask, with -1 meaning none. | 1 fn, 1 seeded */
    char           pad5a4[0x5dc - 0x5a4];
    int            bulletTask;      /* 0x5DC was i5dc (confirmed): bullet_create stores the BULLET task paired with this work area here. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short releaseFlags;      /* 0x5E0 was h5e0 (likely): Cleared at bullet creation; bit 0x8000 is set on deletion and makes fx_scriptTask delete itself. | lhu/sh; |= 0x8000 by bullet_deleteObjectTask when the actor is released (confirmed u16, meaning guess) */
    unsigned short originalOwnerId;      /* 0x5E2 was h5e2 (likely): Holds the low id bits of another owner with 0x8000 as a valid mark, saved at creation or before a transfer to the other side. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  slot5e4;   /* 0x5E4 lbu; index into Side.w100[] (bullet_deleteObjectTask), passed to bullet_transferToSide by bullet_cmdSwitchToOpponentSide (confirmed u8, meaning likely) */
    char           pad5e5[0x5e8 - 0x5e5];
    unsigned char *fxScriptPtr;      /* 0x5E8 was i5e8 (confirmed): fx_scriptTask and fx_scriptSimpleTask read the effect bytecode pointer from it, interpret opcodes there and store the advanced pointer back. | 2 fns, 2 seeded */
    unsigned short ownerOffsetX;      /* 0x5EC was h5ec (likely): bullet_create stores the spawn x offset here and bullet_placeAtOwner adds it (mirrored by facing) to the owner's posX; some effect scripts reuse it. | 1 fn, census-uncertain (only propagated functions) */
    unsigned short ownerOffsetY;      /* 0x5EE was h5ee (likely): bullet_create stores the spawn y offset here and bullet_placeAtOwner adds it (mirrored by flip flags) to the owner's posY. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  hitsLeft;      /* 0x5F0 was b5f0 (likely): Set from a bullet-creation argument, decremented by bullet_handleContact on each processed contact and tested by a jump-if-at-most script command. | 1 fn, census-uncertain (only propagated functions) */
    unsigned char  extraSlot;      /* 0x5F1 was b5f1 (confirmed): Holds the side's extra-task slot index (from side_findFreeExtraSlot) and is passed to side_getExtraTaskByIndex. | 4 fns, 2 seeded */
    char           pad5f2[0x5f4 - 0x5f2];
    int            ownerActor;      /* 0x5F4 was i5f4 (likely): bullet_initWork stores the parent actor work here (0 if none) and FUN_00141cf0 passes it to bullet_placeAtOwner as the owner. | 1 fn, 1 seeded */
    char           pad5f8[0x608 - 0x5f8];
    short          trailReadIndex;      /* 0x608 was s608 (confirmed): aft_ghostTrailTask uses it as the read index into the 74-entry history ring, advancing and wrapping it each replayed frame. | 1 fn, 1 seeded */
    char           pad60a[0x60c - 0x60a];
} Actor;

/* Layout check: the full size (the work area of the Actor tasks). */
typedef char Actor_size_check[sizeof(Actor) == 0x60c ? 1 : -1];

#endif
