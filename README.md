# Plants vs Zombies Fusion — Nintendo Switch port
 
A native Switch wrapper for **Plants vs Zombies Fusion 3.8.1**, a fan project
whose Android build runs on **Unity 2022.3.62f1c1** with **IL2CPP**.

## SD card layout

Download .apk and extract files on your SD card in this layout:
[https://github.com/Teyliu/PVZF-Translation/releases#release-3.6.1_android](https://github.com/silvershadowkat/pvzf-android-translation/releases/tag/v3.8.1-en.6)
 
```
sdmc:/switch/pvz_fusion/
├── pvz_fusion_nx.nro          (this port, after building)
├── libmain.so                 (you provide)
├── libunity.so                (you provide)
├── libil2cpp.so               (you provide)
├── lib_burst_generated.so     (you provide)
└── assets/                    (you provide)
    └── bin/Data/ ...          (data.unity3d, Managed/, Metadata/, ...)
```

Optionally, drop a `cursor.png` (64x64, transparency supported) in the same
folder to replace the on-screen cursor with your own.

### Forwarders

If you launch the game from a Sphaira forwarder, set **Address Space** to
**39-bit** when you create it. The game can crash while loading with the default
36-bit setting.

## Controls
 
Handheld uses the touchscreen.

| Input | Action |
| --- | --- |
| `+` | Toggle the on-screen cursor |
| `-` | Toggle gyro pointing (tilt/turn the controller to aim) |
| Left stick | Move the cursor |
| `L` / `R` | Recenter the cursor to the middle of the screen (helps gyro aiming) |
| `A` / `ZR` / `ZL` | Tap / confirm (ZL and ZR let you play one-handed) |
| D-pad up / down | Adjust sensitivity of whatever is driving the cursor |
| `B` | Android Back |
 
A USB mouse works in both handheld and docked: move to control the cursor,
left-click to tap, and use the scroll wheel to change sensitivity. Plugging one
in switches gyro pointing off, since the two would fight over the same cursor.

## Building

The `source/` tree is already assembled — no extra steps, just build. Requires
[devkitPro](https://devkitpro.org/wiki/Getting_Started) with the **switch-dev**
group plus these portlibs:

```
pacman -S switch-dev
pacman -S switch-mesa switch-libdrm_nouveau switch-sdl2 switch-zlib switch-libpng
```

### Required: patched `libdrm_nouveau`

Stock `switch-libdrm_nouveau` reports the GPU **architecture** (`0x120`) instead of
the full **chipset** id. Mesa's nouveau driver gates hardware ETC2/ASTC on
`chipset == 0x12b` (GM20B — the Switch's Tegra X1), so with the stock library every
ASTC texture is rejected and silently **software-decompressed to RGBA8**. That
inflates texture memory roughly 20× (a 2048×2048 ASTC 6×6 texture goes from ~0.7 MB
to 16 MB), exhausts GPU memory, and the game boots to a **black screen** with audio
and input still working.

Apply `patches/libdrm_nouveau-astc-chipset-fix.patch`, then rebuild and install:

```
cd libdrm_nouveau
patch -p1 -i /path/to/libdrm_nouveau-astc-chipset-fix.patch
make
cp lib/libdrm_nouveau.a $DEVKITPRO/portlibs/switch/lib/
```

The fix is one line in `source/nouveau.c`:

```c
nvdev->base.chipset = info->arch | (info->impl & 0xf);
if (nvdev->base.chipset == 0x120) nvdev->base.chipset = 0x12b;  /* GM20B */
```

Back up the stock `libdrm_nouveau.a` first — and note that `pacman -Syu` will
overwrite it, silently reintroducing the black screen.

### Build

```
make
```

Produces `pvz_fusion_nx.nro`. Both libraries are linked statically, so the patched
`libdrm_nouveau` is baked into the NRO — end users need nothing installed.

# Legal
 
This repository distributes only original
wrapper code (MIT-licensed, see `LICENSE`); it bundles no game code or assets.
The engine libraries and `assets/` are loaded from files you extract from your
own copy. No affiliation with PopCap, EA, or the PvZ Fusion team. "Plants vs
Zombies" is a trademark of its owner; PvZ Fusion is a fan project.
 
Your stick, mouse and gyro sensitivities are remembered in `pointer.cfg`
automatically after in-game adjustment.

## Credits
 
The loader/shim infrastructure (`so_util`, `libc_shim`, `util`, `error`) derives
from the open-source Zookeeper DX Switch port — same Unity minor version — which
in turn builds on the Vita/Switch loader lineage of Andy Nguyen, fgsfds and
TheOfficialFloW, all MIT-licensed. The Fusion-specific JNI, engine patch,
imports, pointer input and main loop in this project are new. Thanks to everyone
in that lineage for making this approach possible.
