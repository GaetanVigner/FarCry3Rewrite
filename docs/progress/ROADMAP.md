# Far Cry 3: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

306 of 326 imports run on `any360::sys`; 20 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| xam | 3 | 0 | 0 | 0 | 3 |
| audio | 5 | 0 | 0 | 0 | 5 |
| video | 12 | 0 | 0 | 12 | 0 |

<details><summary>xam: 3 calls</summary>

`NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetUnregisterKey` (stub)

</details>

<details><summary>audio: 5 calls</summary>

`XAudioGetDuckerAttackTime` (stub) `XAudioGetDuckerHoldTime` (stub) `XAudioGetDuckerLevel` (stub) `XAudioGetDuckerReleaseTime` (stub) `XAudioGetDuckerThreshold` (stub)

</details>

<details><summary>video: 12 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `VdSetDisplayModeOverride` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK audio (XAudio, XMA) | 972 | 67,537 | 0 | 0 | 972 |
| XDK D3D runtime | 639 | 38,961 | 0 | 0 | 639 |
| C runtime (CRT) | 516 | 30,618 | 0 | 0 | 516 |
| XAPI (Win32 layer over the kernel and XAM) | 410 | 25,174 | 0 | 0 | 410 |
| libpng 1.2.15 | 182 | 17,866 | 0 | 0 | 182 |
| XDK D3DX and XGraphics (shader compiler) | 357 | 16,984 | 0 | 0 | 357 |
| XDK Xbox Live and voice (XOnline, XHV) | 213 | 13,257 | 0 | 0 | 213 |
| zlib 1.2.5 | 78 | 8,094 | 0 | 0 | 78 |
| zlib 1.2.3 | 31 | 6,252 | 0 | 0 | 31 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Quazal Rendez-Vous (OnlineCore and Rendez-Vous client) | 6,251 | 228,578 |
| Havok Physics 2010.2.0 | 2,242 | 145,341 |
| Lua 5.1 | 552 | 26,648 |
| libcurl (version not established) | 226 | 21,617 |
| Bink video | 136 | 17,566 |

## 5. Game code as portable C++

152,891 of 152,891 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| default.xex (the game) | 152,891 | 6,246,869 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- the in-game picture (trails of the frames before, a white and green band over the bottom rows) and its frame rate; then playable

## Known problems

- the title screen, the main menu, New Game and the first scene are reached, but the in-game picture is broken: the frames before leave trails and a white and green band covers about the bottom 70 rows (seen on Any360 0.1.1025 and 0.1.1392); about 6 FPS in game on 0.1.1025
