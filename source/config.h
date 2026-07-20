/* config.h -- Plants vs Zombies Fusion 3.6.1 Switch wrapper configuration
 * (forked from the Zookeeper DX / CR3 wrapper config.)
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#ifndef __CONFIG_H__
#define __CONFIG_H__

/* ============================ MEMORY LAYOUT ==============================
 * These are engine-fitting parameters, not game content -- identical to the
 * Zookeeper DX port because PvZ Fusion is the SAME Unity minor version
 * (2022.3.62) and we apply the SAME 256MB->64MB region-granularity patch
 * (see nx_patch_pvz.h). Do not change unless you know the allocator math.
 * ======================================================================== */

// The engine + libc++ + il2cpp heap need a generous newlib heap; the rest of
// system memory is handed to the .so loader (see __libnx_initheap).
#define MEMORY_MB 768

// Anonymous-mmap arena. Unity reserves big region-aligned pools by over-mmapping
// then munmapping the unaligned head/tail. We back anonymous mmaps from a
// dedicated, region-aligned arena with a per-page used-bitmap so sub-range
// munmap frees exactly the trimmed pages. Region granularity is 64MB to match
// the libunity patch.
#define MMAP_ARENA_ALIGN    ((size_t)64 * 1024 * 1024)    // 64MB region granularity (libunity patched 256MB->64MB, nx_patch_pvz.h). NOTE: 16MB was tried and CORRUPTED Unity's Dynamic Heap allocator at init (overlapping regions from the over-map/trim pattern -> null-prev free-list crash). 64MB is the known-good floor.
#define MMAP_ARENA_RESERVE  ((size_t)192 * 1024 * 1024)   // heap-backed cap (14x64MB). History: 1024 worked (127MB spill), 512 FAILED (couldn't fit a 127MB OC-window overflow -> mmap NULL -> Unity crash). 896 = 1.75x the fail point; the enlarged OC window below also cuts how much spills here.

// Stack-region overcommit (OC) arena (see libc_shim.c): PROT_NONE reservations
// held in a stack-region window, committed pages backed from a small heap pool.
#define OC_WINDOW_BYTES     ((size_t)2048 * 1024 * 1024)  // 32x64MB cheap PROT_NONE reservation. Was 1536; the window-finder clamps to the largest stack-region hole (min(this, hole)), so raising the cap lets a run use its full hole and spill fewer reservations into the (real-memory) arena.
// Commit-pool: real memory backing touched pages of the OC window. Unity is told it
// has 512 MB (libc_shim.c __sysconf PHYS_PAGES + dalvik.vm.heapsize), and it reserves
// its heaps as big PROT_NONE regions that route here, so this pool must be able to
// back the full 512 MB Unity believes it has -- at 256 MB the scene load exhausted it
// (~270 MB working set) and the next uncommitted page faulted -> hard OOM crash.
// malloc. UPDATE 2: trimming the pool 1280->1024 + arena 1024->512 fixed the malloc
// OOM (malloc 1409 -> game pushed past the null-buffer crash) but 512 starved the
// arena (see above). Final balance within the ~2945 MB (newlib+arena) budget:
// pool 896 + arena 896 + malloc 1153. Each sits ~1.6-1.8x above its known failure
// point (pool live 551 / arena fail 512 / malloc fail 641). If one OOMs again the
// log names which knob to grow.
#define OC_POOL_BYTES       ((size_t)896 * 1024 * 1024)   // commit-pool (touched pages only); 551 MB live observed, 896 = 1.6x headroom

// Overcommit (alias-region) mode: reserve a big *virtual* window (PROT_NONE
// costs only address space) and commit physical pages on demand -- true
// overcommit, matching Android.
#define MMAP_VIRT_RESERVE   ((size_t)6144 * 1024 * 1024)  // 6 GB virtual reservation window
#define OVERCOMMIT_HEAP_MB  608u                          // newlib malloc + .so load zone

/* ============================ GAME IDENTITY =============================== */

// PvZ Fusion ships the engine as the standard modern Unity trio; libmain.so
// dlopens libunity.so which dlopens libil2cpp.so. (No libcrx/MVGL here -- this
// is a normal IL2CPP game, so main.c loads libmain/libunity/libil2cpp directly
// and these SO_NAME macros are unused, kept only for parity with the base.)
#define SO_NAME      "libunity.so"
#define SO_CPP_NAME  "libil2cpp.so"

// The SD-card folder holding the .nro + the game files.
#define GAME_FOLDER  "pvz_fusion"

#define LOG_NAME    "sdmc:/switch/" GAME_FOLDER "/debug.log"

// Returned for getenv("HOME")/getpwuid()->pw_dir. Point it at the (writable)
// game data root instead of letting the engine deref a NULL passwd.
#define GAME_HOME   "sdmc:/switch/" GAME_FOLDER

// flip to 1 (and rebuild) to get file logging (debug.log) for on-hardware debugging
#define DEBUG_LOG 0   /* recommended ON while bringing the port up */

/* High-volume per-operation traces. These were invaluable for the black-screen /
 * boot-hang triage but are catastrophic for load speed once the game runs: every
 * data.unity3d read/lseek and most mprot calls fflush two lines to the SD card, so
 * a synchronous scene load (~1700 bundle reads) takes minutes instead of seconds
 * and looks like a hang. Keep them OFF for normal play; flip to 1 to re-trace. */
#define TRACE_BUNDLE_IO 0   /* per-read/lseek trace of data.unity3d */
#define TRACE_MPROT     0   /* per-mprotect commit trace */

/* ------------------------- NO RUNTIME CONFIGURATION -----------------------
 * There is no config.txt: nothing is read from the SD card and nothing is
 * written to it. Everything above is a build-time constant, deliberately.
 *
 * The three settings that used to live in config.txt are all gone, and each for
 * its own reason rather than as a group:
 *
 *   portrait   The port renders landscape only (PORTING.md section 5). The
 *              pointer layer maps the touch panel straight onto render space
 *              with no rotation, so a non-zero value would silently break
 *              aiming rather than rotate anything useful.
 *   language   The game's Simplified Chinese path does not work in this port,
 *              which leaves nothing to choose. lang_code() in jni_fake.c
 *              reports English unconditionally; that is the one place to change
 *              if the Chinese path is ever fixed.
 *   screen_*   These were parsed and written but never applied -- the render
 *              size has always come from the panel. Leaving a knob that looks
 *              like it sets the resolution but does not is worse than no knob.
 *
 * The two globals below are the render size in use right now. They are NOT
 * settings: config.c gives them the handheld panel size as a starting value and
 * android_native_update_mode() re-derives them from the docked/handheld state
 * every frame.                                                              */
extern int screen_width;
extern int screen_height;

#endif
