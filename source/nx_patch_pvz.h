/* nx_patch_pvz.h -- in-memory libunity.so patch table for PLANTS VS ZOMBIES
 * FUSION 3.8.1 (Unity 2022.3.62f1c1, arm64).  This is the PvZ equivalent of the
 * Zookeeper DX `nx_patch_libunity()` table.
 *
 * WHAT IT DOES
 *   Unity's block allocator reserves memory in 256MB-aligned regions. On a 4GB
 *   Switch that granularity does not fit the so_loader address space, so we
 *   rewrite the allocator's region-size computation to use 64MB granularity.
 *   Each entry rewrites one 32-bit instruction word: {from} is the stock word,
 *   {to} is the 64MB-granularity word (shift 0x1c->0x1a, mask/const 256MB->64MB,
 *   etc.). The transforms are the SAME as Zookeeper DX; only the offsets differ.
 *
 * HOW THESE OFFSETS WERE DERIVED  (see PORTING.md "Recovering the libunity patch")
 *   The 21 region-granularity words from the proven 62f2 (Zookeeper) table were
 *   located inside THIS 62f1c1 libunity.so. 12 were unique matches; the rest were
 *   pinned by intra-function adjacency (every local delta <0x40 matched the 62f2
 *   layout exactly) and confirmed by disassembling the surrounding allocator code
 *   (the `size >> 28 ... 256MB` region-rounding pattern). Confidence: HIGH.
 *
 * SAFETY
 *   nx_patch_libunity() is VERIFY-FIRST: it reads each target word and only
 *   patches if it already equals {from}; if ANY site mismatches it patches
 *   NOTHING and logs loudly. So a wrong offset here is caught, not catastrophic
 *   -- worst case the game fails to fit memory and you re-check the table.
 *
 * !!! TWO SITES STILL NEED YOU (branch forces) !!!
 *   The 62f2 table had two extra "branch force" words (b.ge->b and ldr->skip)
 *   whose stock encodings (0x540000aa, 0xf9402e68) are far too common to locate
 *   by word search (131 and 255 hits in this binary). They live in a different
 *   function (~0x5d2xxx/0x5d4xxx in 62f2). Leave PVZ_HAVE_BRANCH_FORCES at 0 for
 *   the first boot; the granularity patch alone may be enough. If you hit an
 *   allocator abort during heavy loads, derive them on-hardware (PORTING.md) and
 *   fill PVZ_BRANCH_FORCES in below, then set PVZ_HAVE_BRANCH_FORCES to 1.
 */
#ifndef NX_PATCH_PVZ_H
#define NX_PATCH_PVZ_H

#include <stdint.h>

/* ---- Phase flags for two engine-internal hooks that carry ZOOKEEPER (62f2)
 * offsets in main.c and therefore need re-deriving for THIS 62f1c1 build.
 * Both are OFF for the first bring-up: the game should boot and render without
 * them. Turn each on only after you derive its offsets (see PORTING.md).      */
#define PVZ_HAVE_TIME_FIX      1  /* TimeManager::Update hook @0x4f0480 (async-scene-load frame-0 fix) -- offsets derived, ENABLED */
#define PVZ_HAVE_FINISH_PROBE  0  /* il2cpp finish-flag diagnostic (offset 0x21fd0718) */

/* Firebase-specific first-frame hacks (internetReachability icall, IsGetMessage
 * hook, FirebaseLoading state gate) were Zookeeper boot-coroutine workarounds with
 * no meaning in PvZ. They have been REMOVED from main.c (not merely guarded). This
 * flag is retained only as documentation of intent; nothing references it. The
 * GC-disable and Time.get_* hooks are NOT part of this -- they use PvZ-derived
 * offsets and now run from the il2cpp_init detour (see main.c patch 11). */
#define PVZ_HAVE_FIREBASE_HACKS 0

typedef struct { uint32_t off, from, to; } NxPatchWord;

/* ---- 21 region-granularity sites (256MB -> 64MB) : recovered, HIGH conf. ---
 *  idx  zk_62f2_off   pvz_62f1c1_off   note                                    */
static const NxPatchWord PVZ_PATCH_WORDS[] = {
  /* 0  (zk 0x394058) */ { 0x419694, 0x12be0009, 0x12bf8009 },
  /* 1  (zk 0x394060) */ { 0x41969c, 0x92648d36, 0x92669536 },
  /* 2  (zk 0x396358) */ { 0x419f3c, 0x52a20009, 0x52a08009 }, /* region-round: lsr#0x1c then mov#256MB */
  /* 3  (zk 0x398628) */ { 0x41dc64, 0xd35cfd29, 0xd35afd29 },
  /* 4  (zk 0x39862c) */ { 0x41dc68, 0x52a2000a, 0x52a0800a },
  /* 5  (zk 0x398ad4) */ { 0x41e110, 0x12be000a, 0x12bf800a },
  /* 6  (zk 0x398adc) */ { 0x41e118, 0x92648d36, 0x92669536 },
  /* 7  (zk 0x39aadc) */ { 0x420118, 0xd35cdc33, 0xd35ad433 },
  /* 8  (zk 0x39aae0) */ { 0x42011c, 0xd35cfd15, 0xd35afd15 },
  /* 9  (zk 0x39ab70) */ { 0x4201ac, 0x52a20008, 0x52a08008 }, /* passes 256MB as call arg (allocator cluster) */
  /* 10 (zk 0x39aeac) */ { 0x4204e8, 0xd35cfc28, 0xd35afc28 },
  /* 11 (zk 0x39aebc) */ { 0x4204f8, 0x92646c28, 0x92667428 },
  /* 12 (zk 0x39aec4) */ { 0x420500, 0xd35c9c2a, 0xd35a942a },
  /* 13 (zk 0x39aed8) */ { 0x420514, 0xb25c6feb, 0xb25e77eb },
  /* 14 (zk 0x39aedc) */ { 0x420518, 0xd35cdc29, 0xd35ad429 },
  /* 15 (zk 0x39aee0) */ { 0x42051c, 0xf2a2000b, 0xf2a0800b },
  /* 16 (zk 0x39af20) */ { 0x42055c, 0xcb0a7108, 0xcb0a6908 },
  /* 17 (zk 0x39af38) */ { 0x420574, 0xd368fc28, 0xd366fc28 },
  /* 18 (zk 0x39af48) */ { 0x420584, 0xd35c9c29, 0xd35a9429 },
  /* 19 (zk 0x39cbfc) */ { 0x422238, 0xd368fc28, 0xd366fc28 }, /* +0x18 before site 20 (matches 62f2) */
  /* 20 (zk 0x39cc14) */ { 0x422250, 0xd35c9e89, 0xd35a9689 },
};
#define PVZ_PATCH_WORDS_N ((int)(sizeof(PVZ_PATCH_WORDS)/sizeof(PVZ_PATCH_WORDS[0])))

/* ---- branch/word force sites ---------------------------------------------- */
/* DISABLED: mesa nouveau_mm_allocate is properly fixed now (see PORTING 7).
 * These were crash-era workarounds and are now harmful:
 *  - 0xa14798 staging force: unnecessary; the map path is safe again.
 *  - 0xa0670c/0xa06718 'no-orphan' NOPs: I had the branch sense BACKWARDS.
 *    The fall-through at +0x5c is the ReleaseBuffer/orphan path; the b.hi/b.hs
 *    branched AWAY to reuse. NOP'ing them made EVERYTHING orphan every frame,
 *    which breaks geometry upload (music+input+frames advance, nothing renders).
 * Set back to 1 only with corrected entries if ever needed again. */
#define PVZ_HAVE_BRANCH_FORCES 1
static const NxPatchWord PVZ_BRANCH_FORCES[] = {
  /* BufferGLES::BeginWrite caps gate (crash 6s/6t): jobdata's vertex write ptr
   * came from the GLES buffer MAP path (caps+0x57d != 0 -> DataBufferGLES map ->
   * glMapBufferRange on Switch nouveau GL) and arrived as {lo32=0, hi32=stale} ->
   * UIGeometryJob wrote through it -> data abort at libunity+0x871354 (same PC,
   * 5 crashes). Force the caps read to 0 so EVERY BeginWrite takes the CPU
   * staging path (core::vector heap ptr; EndWrite reads the stored 0 mode byte
   * at buf+0x80 and uploads via glBufferSubData) -- the fully supported
   * no-map-caps fallback. PvZ BufferGLES::BeginWrite body = 0xa3030c (44/44 vs
   * 62f2 0xf51b3c); site = 0xa30338 `ldrb w8,[x0,#0x57d]` -> `movz w8,#0`. */
  { 0xa30338, 0x3955f408, 0x52800008 },
  /* NO-ORPHAN entries REMOVED: branch sense was backwards (see PORTING 8). */
};
#define PVZ_BRANCH_FORCES_N (PVZ_HAVE_BRANCH_FORCES ? \
  ((int)(sizeof(PVZ_BRANCH_FORCES)/sizeof(PVZ_BRANCH_FORCES[0]))) : 0)

#endif /* NX_PATCH_PVZ_H */
