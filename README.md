# Galar Native

*(formerly PKShield)*

[![Latest release](https://img.shields.io/github/v/release/simipoB/Galar-Native-Android?label=release)](https://github.com/simipoB/Galar-Native-Android/releases/latest) [![Downloads](https://img.shields.io/github/downloads/simipoB/Galar-Native-Android/total)](https://github.com/simipoB/Galar-Native-Android/releases) [![License: GPL-3.0-or-later](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)](LICENSE) [![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-support-FFDD00?logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/simipob)

**Pokémon Sword and Shield (Switch, update 1.3.2) running natively on Android.** This is not emulation. The game's own ARM64 code runs on the phone, and its graphics are drawn by a native Vulkan renderer.

> [!NOTE]
> **Version 1.1** is current: [download it](https://github.com/simipoB/Galar-Native-Android/releases/latest). It adds a new native Vulkan renderer, a steady 40 fps on 120 Hz screens and a 60 fps Turbo button. It was tested on a Galaxy S25+ (Snapdragon 8 Elite, Adreno 830). Other phones may behave differently: see [Compatibility](#compatibility).

> [!IMPORTANT]
> **No game files, code, shaders or keys are included.** You need your own dump of the game (base game + update 1.3.2) and the `prod.keys` from your own Switch.

**Contents:** [Get started](#get-started) · [What's new in 1.1](#whats-new-in-11) · [Playing](#playing) · [Settings](#settings-) · [Local play](#local-play) · [Mods and cheats](#mods-and-cheats) · [Saves and players](#saves-and-players) · [Compatibility](#compatibility) · [Known problems](#known-problems) · [Reporting a problem](#reporting-a-problem) · [Support the project](#support-the-project) · [Building](#building) · [License](#license)

## Get started

**You need:**

- Android 12 or later, a 64-bit (arm64) phone, and Vulkan 1.0 or later.
- About 15 GB of free space for each game.
- 8 GB of RAM or more is best. On 6 GB phones, the app picks lighter settings for you.

**Steps:**

1. Install `GalarNative-v1.1.apk` from [Releases](https://github.com/simipoB/Galar-Native-Android/releases/latest).
2. Open the app and tap **Choose game files**. Pick the base game, the 1.3.2 update and any DLC (`.nsp` or `.xci`). You can pick them all at once. Compressed files (`.nsz`, `.xcz`) must be decompressed first.
3. Tap **Choose keys** and pick your `prod.keys` (add `title.keys` if your dump needs it). Your keys stay in the app's private storage and are never uploaded.
4. Tap **Set up the game**. Setup detects Sword or Shield from your files. When it finishes, the game starts.

One app runs both Sword and Shield. Each game has its own setup, saves, settings and mods, and its own home-screen shortcut.

**Updating:** install the new APK over the old one. Your setup, saves and shaders are kept, including from PKShield and Galar Native 1.0 / 1.01. The app can also update itself: ☰ → About → Updates finds new full releases here and installs them after you confirm. To turn the check off, use **Look for updates when the app starts**.

**Official builds** are signed with this key:
`SHA-256: a5f49b44b6181758d82504f3beb0851c92093f454c792b49688728130673a070`
Any other build shows "Unofficial build". The in-app updater only installs builds signed with this key.

## What's new in 1.1

- **New native Vulkan renderer**, on by default. It's faster and smoother on most phones, and uses about 350 MB less memory on our test phone. The older engine is still included for troubleshooting (see [Known problems](#known-problems)).
- **40 fps on Auto** on 120 Hz screens (30 fps on other screens), held steady. **Turbo** runs at up to 60 fps while the game keeps its normal speed.
- **Automatic resolution and a heat guard.** In heavy scenes and when the phone gets warm, the 3D picture is drawn smaller to keep the frame rate steady. The 3D render scale slider now works everywhere.
- **Faster starts:** shaders are kept on disk after they are first built, so later starts are faster and have less stutter.
- **New in ☰:** Continue at once (skip the title screen), Hide the HUD, Take a screenshot, Save backups and Auto egg-walk.
- **Touch in battles:** tap moves and battle buttons directly. The on-screen Back button works.
- **Better support for Mali, Xclipse and PowerVR GPUs.** If the GPU stops responding, the crash message now says so and offers to send a report.
- Frame generation is off in this release.

Each version's full notes are on the [releases page](https://github.com/simipoB/Galar-Native-Android/releases).

## Playing

- **Touch:** on-screen controls, with **☰** (the settings menu) next to −. In battles you can tap moves and buttons directly. A two-finger tap presses B.
- **Controllers:** connecting one hides the touch controls. Hold **−** and **+** together for 1 second to open ☰, or hold **−** for 3 seconds to remap buttons. Rumble works on controllers and on the phone.
- **Handhelds** (AYN Odin / Thor, Retroid Pocket, AYANEO, Anbernic, Logitech G Cloud and similar) are detected, and their built-in controls are used from the start.
- **Controller shortcuts:** − + ZR turns Turbo on or off, − + ZL starts Auto egg-walk, − + L hides the HUD, − + R rerolls a Max Raid Den.

### The Quick page (☰)

| | |
| --- | --- |
| **Turbo** | Up to 60 fps at the game's normal speed, where the phone can hold it. |
| **Auto egg-walk** | Get on the bike in an open spot and turn it on. You ride in circles until every egg in your party hatches. Press any button to stop. |
| **Hide the HUD** | For screenshots. Shows nothing but the game world until you show the HUD again. |
| **Reroll den** | At a Max Raid Den: choose Invite Others (with Local play on Solo), then Reroll den. The game moves on one day and the den gets a new Pokémon. |
| **Take a screenshot** | Saves the game's picture, without the touch controls, to `Pictures/Galar Native`. |
| **Save backups** | A copy of your save from each of the last 8 play sessions. |

## Settings (☰)

Settings marked "next start" are applied the next time the game starts. ☰ → System → **Restart the game** does that for you.

| Page | Setting | Choices |
| --- | --- | --- |
| Display | Picture | 16:9, Fill, 20:9 (for widescreen mods), Widescreen (the camera made as wide as your screen; the HUD is stretched) |
| | Upscaling | Auto, Sharp, SGSR, FSR 1, Smooth |
| | Colour | Natural, Vibrant, Cinematic |
| | Performance overlay | Off, On (fps, temperature, GPU, memory, battery) |
| Performance | Graphics | Auto, High, Low, Adaptive, Lowest |
| | Mode | Auto, Quality (full effects), Performance (3D at 720p, cooler) |
| | Resolution | 720p, 1080p, 1440p (next start) |
| | 3D render scale | Auto, or 35–100 %. Text and menus stay sharp |
| | Frame rate | Auto (40 fps on 120 Hz screens, else 30), 30, 40, 60 (up to 60, falling to 40 or 30 when needed) |
| | Shadows | Auto, Normal, Low, Lowest (next start) |
| | Draw distance | 50–200 % for grass and field details (next start) |
| | Power | Balanced, Battery saver |
| | Textures | Auto, Full, Half |
| Controls | | Button layout, remapping, rumble, camera sensitivity, fixed or floating sticks, L3 / R3, vibrate on press, touch control size, opacity and position |
| Mods, Cheats, Saves | | See [Mods and cheats](#mods-and-cheats) and [Saves and players](#saves-and-players) |
| Online | Local play | Off, Solo, On, and an online room (see [Local play](#local-play)) |
| System | | Game clock (den skip), skip the opening, Continue at once, graphics driver, language, pause or keep playing in the background, Quit, Restart |
| About | | Version, official / unofficial build, Updates |

**Auto** rates your phone's CPU, GPU and memory and picks settings to match. While you play, it keeps the frame rate steady and the phone cool. The menu shows what Auto picked. Your own choices always take priority.

**Graphics driver:** use the phone's own driver, Mesa **Turnip** (Adreno) or **PanVK** (Mali), or install any driver package (`.zip`). Drivers are downloaded separately.

**Languages:** English, Español, Português, Français, 日本語 (Auto follows the phone).

## Local play

Link battles, trades and Max Raids work with nearby phones on the same Wi-Fi, or with friends anywhere through an **Online room** ([host your own server](dm/server/README.md), for example on Railway). Mods must be off. Nintendo's online services (Surprise Trade, online battles and raids) are not available.

## Mods and cheats

- **Mods:** import a mod `.zip` (`romfs/` file replacements, `exefs/*.pchtxt` patches for 1.3.2) and turn mods on or off in ☰ → Mods. **Order and notes** sets the load order (higher wins), warns when two mods replace the same files, and keeps each mod's readme. If the game crashes with mods on, they are turned off at the next start. When your mods change, any new shaders they bring are translated before the game starts (a short wait, once).
- **Cheats:** add them by hand or import a cheat `.txt` in ☰ → Cheats.

Mods stay separate from the app: nothing from a mod is bundled with it.

## Saves and players

- **Players:** sharing the phone? Add a player for each person on the setup screen, under **Save data** (with two games: **Set up or manage a game**; with one: hold the app icon → **Settings**). Each player gets their own save in both games. Your existing save stays as Player 1, and the app shows who is playing before the game starts.
- **Start over** begins a new game for the current player and keeps the old save as a backup. **Restore the previous save** brings it back.
- **Export / import** your save as a `.zip` from the setup screen. You don't need Android/data access or a reinstall.
- **Save backups** (☰ → Quick) keeps a copy from each of the last 8 sessions. Put one back and the game uses it from the next start, and your current save is kept as a backup too.

## Compatibility

Only the Galaxy S25+ was tested for 1.1. Reports from other phones help a lot.

| GPU | Driver | Status |
| --- | --- | --- |
| **Adreno 6xx–8xx** (Snapdragon 845 and later) | Qualcomm or Turnip | Plays. Locked 40 fps in the field on Adreno 830. Turnip helps with older Qualcomm drivers (#44). |
| **Mali G57 / G68 / G77 / G78** | Stock or PanVK | Starts. The stock driver had rendering gaps (#32); try PanVK if you see them. |
| **Mali G52 / G72 / G76** | Stock or PanVK | Low settings. |
| **Mali G610–G925, Immortalis** | Stock or PanVK | Arm's own driver showed a white screen in earlier versions (#215, #227, #282, #311, #316). If 1.1 still does on your phone, use PanVK. |
| **Xclipse 540 / 940** | Stock | Earlier crashes fixed (#41, #45). Awaiting reports. |
| **PowerVR** (Tensor G5 / G6) | Stock | Untested. |

## Known problems

- Nintendo's online services are not available.
- Wild Area water looks darker than on the Switch.
- Frame generation is off in this release.
- Dynamax crash on some phones (#211). If it happens to you, please attach the log.
- Occasional short hitches during play.
- If the new renderer misbehaves on your phone, the older engine is still included: add the line `DM_RENDERER=old` to `env.txt` in `Android/data/com.nxnative.pokemonshield/files`, then restart the game. Please also report the problem.

## Reporting a problem

[Open an issue](https://github.com/simipoB/Galar-Native-Android/issues) with your phone model, GPU, Android version, the graphics driver you use, and the log:

- `Documents/Galar Native/Logs/PokemonSword-log.txt` or `…/PokemonShield-log.txt`
- After a crash, attach `…-log-previous.txt` (the run before). If the Documents folder can't be written, logs go to `Download/`.
- **Easiest:** ☰ → System → **Make a debug report** puts the logs and your phone's GPU and driver details into one ZIP in `Download/` and opens a GitHub issue with them filled in. No game files or saves are included.
- For a slow scene, ☰ → System → **Bug reports** records a frame you can attach.

See [CONTRIBUTING.md](CONTRIBUTING.md) for more.

## Support the project

Galar Native is free, and it will stay free. If you enjoy it and want to say thanks, you can buy me a coffee:

<a href="https://buymeacoffee.com/simipob"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me a Coffee" height="45"></a>

It's never required, and every version stays free either way. A bug report with a log helps just as much: see [Reporting a problem](#reporting-a-problem).

## Building

```sh
bash scripts/build_apk_pc.sh    # → GalarNative.apk (Sword + Shield)
```

Runs on Linux, or on Windows through WSL. The script fetches the tools it needs. See [docs/BUILDING.md](docs/BUILDING.md). Your own builds show "Unofficial build".

## License

Galar Native is free software under the **GNU General Public License, version 3 or later** ([LICENSE](LICENSE), [NOTICE](NOTICE)). You may use, share and change it. Anything you distribute that is based on it must use the same license and come with its source. The code that came from d2r-mobile / nxnative, and Galar Native's code from before the switch to the GPL, also remain under their original [MIT notice](LICENSE-MIT). Lossless Scaling is not included: its frame generation option uses the `Lossless.dll` from your own copy.

## Credits

- **[d2r-mobile](https://github.com/jhaizhou-ops/d2r-mobile)** and **nxnative** (MIT): the engine this is built on.
- **Ryujinx** (MIT): shader translator. **[LibHac](https://github.com/Thealexbarney/LibHac)**: NSP / XCI reading.
- **[libadrenotools](https://github.com/bylaws/libadrenotools)** (BSD-2-Clause) and **Mesa Turnip / PanVK**: custom drivers.
- **[Snapdragon Game Super Resolution](https://github.com/SnapdragonStudios/snapdragon-gsr)** (Qualcomm, BSD-3-Clause): the SGSR upscaler.
- **[Atmosphère](https://github.com/Atmosphere-NX/Atmosphere)**, **yuzu**: references.
- **SPIRV-Cross**, **CPython**, **capstone**, **LZ4**, **libvpx**, **stb_vorbis**, **Vulkan Headers**, **DejaVu Sans**, **native_app_glue**.

Pokémon, Pokémon Sword and Pokémon Shield are trademarks of Nintendo, Creatures Inc. and GAME FREAK inc. This project is not affiliated with or endorsed by them.
