/* unity_entrypoints.h -- UnityPlayer native methods recovered from
 * libunity.so's JNI_OnLoad  (PLANTS VS ZOMBIES FUSION 3.6.1, Unity
 * 2022.3.62f1c1, arm64 / IL2CPP).
 *
 * These were auto-extracted from THIS build's libunity.so with
 * tools/extract_entrypoints.py.  JNI_OnLoad is at 0x679434 and calls 10
 * RegisterNatives helpers; helper #1 registers the 26 UnityPlayer natives
 * below (the drive surface), the other 9 register Swappy frame-pacing
 * (ignored -- we run our own loop) and stub SDK classes
 * (ARCore/Camera2/HFP/audio-volume/orientation/softinput) we never invoke.
 *
 * IMPORTANT: these offsets are LINK-TIME addresses for THIS EXACT libunity.so
 * (BuildID xxHash a86f977b92aba1b6). If the game is patched/updated, re-run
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
#define OFF_JNI_OnLoad                    0x679434 /* (JavaVM*,reserved)->jint  caches VM, registers natives */

/* drive-critical */
#define OFF_initJni                       0x678630 /* (env,thiz,Context)                 */
#define OFF_nativeRecreateGfxState        0x678864 /* (env,thiz,int,Surface)  set surface*/
#define OFF_nativeSendSurfaceChangedEvent 0x6788cc /* (env,thiz)                         */
#define OFF_nativeRender                  0x678924 /* (env,thiz)->Z   per-frame; false=stop */
#define OFF_nativeInjectEvent             0x678984 /* (env,thiz,InputEvent,int)->Z input */
#define OFF_nativePause                   0x6786cc /* (env,thiz)->Z                      */
#define OFF_nativeResume                  0x678730 /* (env,thiz)                         */
#define OFF_nativeFocusChanged            0x678810 /* (env,thiz,Z)                       */
#define OFF_nativeDone                    0x67863c /* (env,thiz)->Z   shutdown           */
#define OFF_nativeApplicationUnload       0x6787c0 /* (env,thiz)                         */
#define OFF_nativeLowMemory               0x678778 /* (env,thiz)                         */
#define OFF_nativeOrientationChanged      0x67937c /* (env,thiz,int,int)                 */

/* secondary / usually unused for a port */
#define OFF_nativeUnitySendMessage        0x678f90 /* (env,thiz,String,String,byte[])    */
#define OFF_nativeMuteMasterAudio         0x6791a0 /* (env,thiz,Z)                       */
#define OFF_nativeGetNoWindowMode         0x6793dc /* (env,thiz)->Z                      */
#define OFF_nativeIsAutorotationOn        0x679140 /* (env,thiz)->Z                      */
#define OFF_nativeSetLaunchURL            0x6791fc /* (env,thiz,String)                  */
#define OFF_nativeHidePreservedContent    0x679334 /* (env,thiz)                         */

/* soft keyboard (route via SoftInputProvider stub; not needed for first boot) */
#define OFF_nativeSetInputArea            0x678c78
#define OFF_nativeSetKeyboardIsVisible    0x678cf8
#define OFF_nativeSetInputString          0x678d50
#define OFF_nativeSetInputSelection       0x678df0
#define OFF_nativeSoftInputClosed         0x678f40
#define OFF_nativeSoftInputCanceled       0x678e58
#define OFF_nativeSoftInputLostFocus      0x678ea8
#define OFF_nativeReportKeyboardConfigChanged 0x678ef8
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
 *   choreographer   nOnChoreographer                     @0xc1b8c8
 *   swappy          nOnRefreshPeriodChanged              @0xc1dbc8
 *                   nSetSupportedRefreshPeriods          @0xc1d9e8
 *   ARCore          initializeARCore/pause/resume        @0x654848/0x6548ac/0x654900
 *   Camera2         initCamera2Jni/deinit/frameReady/... @0x671930 ...
 *   HFP audio       initHFPStatusJni/deinit              @0x657adc/0x657b28
 *   audio volume    onAudioVolumeChanged                 @0x65de40
 *   query status    nativeStatusQueryResult              @0x656c9c
 *   orient lock     nativeUpdateOrientationLockState     @0x65e084
 *   softinput type  nativeGetSoftInputType               @0x6513f8
 * -------------------------------------------------------------------------- */

#endif /* UNITY_ENTRYPOINTS_H */
