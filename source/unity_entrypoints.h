/* unity_entrypoints.h -- UnityPlayer native methods recovered from
 * libunity.so's JNI_OnLoad  (PLANTS VS ZOMBIES FUSION 3.8.1, Unity
 * 2022.3.62f1c1, arm64 / IL2CPP).
 *
 * These were auto-extracted from THIS build's libunity.so with
 * tools/extract_entrypoints.py.  JNI_OnLoad is at 0x68b9b8 and calls 10
 * RegisterNatives helpers; helper #1 registers the 26 UnityPlayer natives
 * below (the drive surface), the other 9 register Swappy frame-pacing
 * (ignored -- we run our own loop) and stub SDK classes
 * (ARCore/Camera2/HFP/audio-volume/orientation/softinput) we never invoke.
 *
 * IMPORTANT: these offsets are LINK-TIME addresses for THIS EXACT libunity.so
 * (BuildID xxHash 8856904d639570b0). If the game is patched/updated, re-run
 *   python3 tools/extract_entrypoints.py libunity.so
 * and paste the new offsets here.
 *
 * Runtime address = unity_mod.load_virtbase + offset (the .so links at base 0).
 * The method set is IDENTICAL to the Zookeeper DX (2022.3.62f2) port -- only the
 * offsets differ -- so the drive code in main.c is unchanged apart from these.
 */
#ifndef UNITY_ENTRYPOINTS_H
#define UNITY_ENTRYPOINTS_H

#include <stdint.h>
#include "so_util.h"

/* ---- UnityPlayer native method offsets (link-time vaddr) ---------------- */
/* JNI_OnLoad */
#define OFF_JNI_OnLoad                    0x68b9b8 /* (JavaVM*,reserved)->jint  caches VM, registers natives */

/* drive-critical */
#define OFF_initJni                       0x68abb4 /* (env,thiz,Context)                 */
#define OFF_nativeRecreateGfxState        0x68ade8 /* (env,thiz,int,Surface)  set surface*/
#define OFF_nativeSendSurfaceChangedEvent 0x68ae50 /* (env,thiz)                         */
#define OFF_nativeRender                  0x68aea8 /* (env,thiz)->Z   per-frame; false=stop */
#define OFF_nativeInjectEvent             0x68af08 /* (env,thiz,InputEvent,int)->Z input */
#define OFF_nativePause                   0x68ac50 /* (env,thiz)->Z                      */
#define OFF_nativeResume                  0x68acb4 /* (env,thiz)                         */
#define OFF_nativeFocusChanged            0x68ad94 /* (env,thiz,Z)                       */
#define OFF_nativeDone                    0x68abc0 /* (env,thiz)->Z   shutdown           */
#define OFF_nativeApplicationUnload       0x68ad44 /* (env,thiz)                         */
#define OFF_nativeLowMemory               0x68acfc /* (env,thiz)                         */
#define OFF_nativeOrientationChanged      0x68b900 /* (env,thiz,int,int)                 */

/* secondary / usually unused for a port */
#define OFF_nativeUnitySendMessage        0x68b514 /* (env,thiz,String,String,byte[])    */
#define OFF_nativeMuteMasterAudio         0x68b724 /* (env,thiz,Z)                       */
#define OFF_nativeGetNoWindowMode         0x68b960 /* (env,thiz)->Z                      */
#define OFF_nativeIsAutorotationOn        0x68b6c4 /* (env,thiz)->Z                      */
#define OFF_nativeSetLaunchURL            0x68b780 /* (env,thiz,String)                  */
#define OFF_nativeHidePreservedContent    0x68b8b8 /* (env,thiz)                         */

/* soft keyboard (route via SoftInputProvider stub; not needed for first boot) */
#define OFF_nativeSetInputArea            0x68b1fc
#define OFF_nativeSetKeyboardIsVisible    0x68b27c
#define OFF_nativeSetInputString          0x68b2d4
#define OFF_nativeSetInputSelection       0x68b374
#define OFF_nativeSoftInputClosed         0x68b4c4
#define OFF_nativeSoftInputCanceled       0x68b3dc
#define OFF_nativeSoftInputLostFocus      0x68b42c
#define OFF_nativeReportKeyboardConfigChanged 0x68b47c
#define OFF_nativeSendSurfaceChanged      OFF_nativeSendSurfaceChangedEvent

/* ---- JNI native signatures: ret (*)(JNIEnv*, jobject thiz, args...) ----- */
typedef void     (*fn_initJni)(void*,void*,void*);
typedef void     (*fn_gfxstate)(void*,void*,int32_t,void*);
typedef void     (*fn_v)(void*,void*);
typedef uint8_t  (*fn_z)(void*,void*);
typedef void     (*fn_vz)(void*,void*,int32_t);
typedef uint8_t  (*fn_inject)(void*,void*,void*,int32_t);
typedef void     (*fn_orient)(void*,void*,int32_t,int32_t);

#define UNITY_RESOLVE(mod, off) ((void*)((uintptr_t)(mod).load_virtbase + (off)))

/* ===========================================================================
 * Drive sequence (what the Java UnityPlayer does; you do it in main.c):
 *
 *   initJni(env, thiz, fake_context);                 // early init
 *   nativeRecreateGfxState(env, thiz, 0, fake_surface);// give it the surface
 *   nativeSendSurfaceChangedEvent(env, thiz);          // engine builds GL state
 *   for (;;) {
 *       // input: nativeInjectEvent(env,thiz, motionEvent, deviceId);  // see NOTE
 *       if (!nativeRender(env, thiz)) break;            // false == engine wants out
 *   }
 *   nativeApplicationUnload(env, thiz);  nativeDone(env, thiz);
 *
 * NOTE on input: nativeInjectEvent takes a Java InputEvent/MotionEvent jobject,
 * which the engine then queries back via JNI (getActionMasked/getX/getY/
 * getPointerId/getPointerCount...). Feeding touch/keys needs the fake
 * MotionEvent/KeyEvent handles in jni_fake.c (stateful handles whose getters
 * return the values you stashed). PvZ Fusion is a touch game, so this path is
 * load-bearing -- see PORTING.md "Input".
 * =========================================================================== */

/* ---- Non-UnityPlayer native tables also present in this build (FYI) -------
 * We do NOT register/drive these; listed only so nobody re-hunts them.
 *   choreographer   nOnChoreographer                     @0xc3747c
 *   swappy          nOnRefreshPeriodChanged              @0xc3977c
 *                   nSetSupportedRefreshPeriods          @0xc3959c
 *   ARCore          initializeARCore/pause/resume        @0x666dcc/0x666e30/0x666e84
 *   Camera2         initCamera2Jni/deinit/frameReady/... @0x683eb4 ...
 *   HFP audio       initHFPStatusJni/deinit              @0x66a060/0x66a0ac
 *   audio volume    onAudioVolumeChanged                 @0x6703c4
 *   query status    nativeStatusQueryResult              @0x669220
 *   orient lock     nativeUpdateOrientationLockState     @0x670608
 *   softinput type  nativeGetSoftInputType               @0x66397c
 * -------------------------------------------------------------------------- */

#endif /* UNITY_ENTRYPOINTS_H */
