# Galar Native

*(formerly PKShield)*

[![Latest release](https://img.shields.io/github/v/release/simipoB/Galar-Native-Android?label=release)](https://github.com/simipoB/Galar-Native-Android/releases/latest) [![Downloads](https://img.shields.io/github/downloads/simipoB/Galar-Native-Android/total)](https://github.com/simipoB/Galar-Native-Android/releases) [![License: GPL-3.0-or-later](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)](LICENSE) [![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-support-FFDD00?logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/simipob)

**Pokémon Sword and Shield (Switch, update 1.3.2) running natively on Android.** This is not emulation. The game's own ARM64 code runs on the phone, and its graphics are drawn by a native Vulkan renderer.

> [!CAUTION]
> **Only Snapdragon (Adreno) and Exynos phones with an Xclipse GPU (2200, 1480 and newer) are supported.** Mali and PowerVR phones are not, and that includes older Exynos chips with a Mali GPU, MediaTek and Google Tensor. 1.2.0's engine was only played on a Snapdragon phone. If 1.1.16 runs well on your unsupported phone, stay on it: Android does not let you go back to an older version without uninstalling the app, which also removes its data. Export your save first if you try 1.2.0 anyway.

> [!NOTE]
> **Version 1.2.6** is current: [download it](https://github.com/simipoB/Galar-Native-Android/releases/latest). 1.1.16 was announced as the last release; 1.2.0 was an extra one on top of it, with a lot of work on speed, heat and crashes, and 1.2.1 adds a fix for online rooms and a new settings menu. 1.2.2 adds the **BUG CAPTURE** button, 1.2.3 fixes the **720p** resolution option and changes two settings for Exynos phones, and 1.2.4 fixes the jumping crowd in the gym stadiums. 1.2.5 moves the performance overlay clear of rounded screen corners, keeps the game running when the phone's audio gets stuck, and tries graphics that crashed the driver again in a simpler form before leaving them out. 1.2.6 brings over the fixes made for Paldea Native since then (picture faults, 60 fps, memory, Exynos, Mali and PowerVR) and makes playing with friends simpler: **Play together** in ☰ → Online. **It is the final version: no more updates are planned.**

> [!IMPORTANT]
> **No game files, code, shaders or keys are included.** You need your own dump of the game (base game + update 1.3.2) and the `prod.keys` from your own Switch.

**Contents:** [Get started](#get-started) · [What's new in 1.2](#whats-new-in-12) · [Playing](#playing) · [Settings](#settings-) · [Local play](#local-play) · [Mods and cheats](#mods-and-cheats) · [Saves and players](#saves-and-players) · [Compatibility](#compatibility) · [Known problems](#known-problems) · [Reporting a problem](#reporting-a-problem) · [Support the project](#support-the-project) · [Building](#building) · [License](#license)

## Get started

**You need:**

- Android 12 or later, a 64-bit (arm64) phone, and Vulkan 1.0 or later.
- About 15 GB of free space for each game.
- 8 GB of RAM or more is best. On 6 GB phones, the app picks lighter settings for you.

**Steps:**

1. Install the newest `GalarNative-v<version>.apk` (for example `GalarNative-v1.2.1.apk`) from [Releases](https://github.com/simipoB/Galar-Native-Android/releases/latest).
2. Open the app and tap **Choose game files**. Pick the base game, the 1.3.2 update and any DLC (`.nsp` or `.xci`). You can pick them all at once. Compressed files (`.nsz`, `.xcz`) must be decompressed first. A dump from a Switch 2 console in one `.nup` file works too: choose it alone. It needs no keys.
3. Tap **Choose keys** and pick your `prod.keys` (add `title.keys` if your dump needs it). Your keys stay in the app's private storage and are never uploaded.
4. Tap **Set up the game**. Setup detects Sword or Shield from your files. When it finishes, the game starts.

One app runs both Sword and Shield. Each game has its own setup, saves, settings and mods, and its own home-screen shortcut.

**Updating:** install the new APK over the old one. Your setup, saves and shaders are kept, including from PKShield and Galar Native 1.0 / 1.01. The app can also update itself: ☰ → System → About → Updates finds new full releases here and installs them after you confirm. To turn the check off, use **Look for updates when the app starts**.

**Official builds** are signed with this key:
`SHA-256: a5f49b44b6181758d82504f3beb0851c92093f454c792b49688728130673a070`
Any other build shows "Unofficial build". The in-app updater only installs builds signed with this key.

## What's new in 1.2

- **Choose how the game runs** in ☰ → Performance: **Auto** (the app picks for your phone; the default), **Graphics** (full picture, 30 fps), **Performance** (60 fps, or 40 where the chip has less room, the 3D a little softer) or **Battery saver** (30 fps, cooler). Performance is offered on fast chips only.
- **Test this phone** (☰ → Performance): runs each mode for a moment where you stand, measures frame rate, late frames, power and heat, and says which one your phone holds. It takes about a minute and a half.
- **Play for…**: choose 1 to 4 hours, and the game saves power only when the battery would not last that long.
- **Cooler and steadier:** less work for the processor and the graphics chip, 30 fps while nobody plays, and several causes of late frames fixed.
- **Less stutter:** the game's graphics pipelines are prepared ahead, area by area, instead of when something first comes into view.
- **Sharper below 100 %:** full-screen effects now read exactly the pixel they draw, so a lower 3D render scale loses less detail. FSR 1 works in the new renderer too.
- **Smooth motion** (experimental, ☰ → Performance): in-between pictures made by [ZeroFG](https://github.com/ZeroFGLabs/ZeroFG), so 30 fps moves like 60. Nothing to install. Input shows a little later. The Graphics mode turns it on where the phone is fast enough.
- **Picture quality: Quality** (☰ → Performance): always the full 1080p, with full shadow and texture filtering.
- **Crash fixes:** the memory failure behind the Dynamax and story crashes (#211) and the crash right after Eternatus (#411). The end credits finish. The loading screens at doors are now noticed and run at full speed (#379).
- **Save backups while you play:** a copy every 20 minutes once the game has saved, on top of the one made at each start.
- **New control settings:** invert camera, vibration strength. The touch stick follows the finger properly on 1440p screens.
- **Exynos (Xclipse):** a fix for a graphics hang (#39). We have no such phone, so it is untested.
- **60 fps comes back** (1.2.6) about a second after a hitch or a loading screen, and the automatic resolution goes back up after a heavy scene or a warm phone.
- **Play together** (1.2.6, ☰ → Online): one tap makes a room, and friends join with its code. You see who is there, write short messages, and keep your place when the connection drops for a moment.

Each version's full notes are on the [releases page](https://github.com/simipoB/Galar-Native-Android/releases).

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

### The Game page (☰)

| | |
| --- | --- |
| **Turbo** | Up to 60 fps at the game's normal speed, where the phone can hold it. |
| **Auto egg-walk** | Get on the bike in an open spot and turn it on. You ride in circles until every egg in your party hatches. Press any button to stop. |
| **Hide the HUD** | For screenshots. Shows nothing but the game world until you turn it off again. |
| **Reroll den** | At a Max Raid Den: choose Invite Others (with Local play on Solo), then Reroll den. The game moves on one day and the den gets a new Pokémon. |
| **Screenshot** | Saves the game's picture, without the touch controls, to `Pictures/Galar Native`. |
| **Save backups** | A copy of your save from each of the last 8 play sessions. |

## Settings (☰)

Settings marked "next start" are applied the next time the game starts. ☰ → Game → **Restart the game** does that for you. With a controller, move with the D-pad or the stick, press A to choose, L and R to change page and B to go back.

| Page | Setting | Choices |
| --- | --- | --- |
| Game | | Back to the game, screenshot, save backups, button remapping, performance overlay, Turbo, photo mode, Hide the HUD, Auto egg-walk, the game clock (den skip), Restart, Quit |
| Performance | How the game runs | Auto, Graphics, Performance, Battery saver, or Custom (your own mix of the settings below); **Test this phone** measures them |
| | Frame rate | Auto (40 fps on 120 Hz screens, else 30), 30, 40, 60 (up to 60, falling to 40 or 30 when needed) |
| | Smooth motion | Off, On (experimental: in-between pictures, so 30 fps moves like 60; input shows a little later) |
| | When nobody plays | 30 fps after 2 minutes without input, No change |
| | Picture quality | Balanced, Quality (always full 1080p; next start) |
| | 3D render scale | Auto, or 35–100 %. Text and menus stay sharp |
| | Resolution | 720p, 1080p, 1440p (next start) |
| | Shadows | Auto, Normal, Low, Lowest (next start) |
| | Draw distance | 50–200 % for grass and field details (next start) |
| | Play for | Off, 1 to 4 hours |
| | Power | Balanced, Battery saver |
| Performance → Advanced | Graphics | Auto, High, Low, Adaptive, Lowest |
| | Mode | Auto, Quality (full effects), Performance (3D at 720p, cooler) |
| | Effects shading | Auto, Lighter, Full |
| | Textures | Auto, Full, Half |
| |  | Texture format, calibration, frame captures and tests for bug reports |
| Display | Picture | 16:9, Fill, 20:9 (for widescreen mods), Widescreen (the camera made as wide as your screen; the HUD is stretched) |
| | Colour | Natural, Vibrant, Cinematic |
| | Upscaling | Auto, Sharp, SGSR, FSR 1, Smooth |
| | Edge smoothing | Off, Light, Strong |
| | Steady picture | Off, On (spots that flicker every frame are held steady) |
| Controls | | Button layout, remapping, rumble, camera sensitivity, invert camera, vibration strength, fixed or floating sticks, L3 / R3, vibrate on press, touch control size, opacity and position |
| Mods, Cheats, Saves | | See [Mods and cheats](#mods-and-cheats) and [Saves and players](#saves-and-players) |
| Online | Local play | Auto (from Y), Off, Solo, On, a friend's VPN address, and **Play together**: rooms for players anywhere (see [Local play](#local-play)) |
| System | | Language, pause or keep playing in the background, skip the opening, Continue at once, graphics driver, debug report, About (version, official / unofficial build, Updates) |

**Auto** rates your phone's CPU, GPU and memory and picks settings to match. While you play, it keeps the frame rate steady and the phone cool. The menu shows what Auto picked. Your own choices always take priority.

**Graphics driver** (☰ → System → Graphics driver): the phone's own driver is the default and the safest choice. A driver package is optional, for speed or for a drawing problem on your phone:

- **Adreno 6xx–8xx:** Mesa **Turnip** (often faster), or a newer Qualcomm driver package.
- **Xclipse** (Exynos 2200 and newer): Mesa **RADV for Xclipse** (experimental), or a newer Samsung driver package.

Choose the package's `.zip` in that menu; the app ships and downloads none. A package made for another GPU is refused. If a package does not load, fails the driver check, or closes the game twice while it starts, the app goes back to the phone's own driver by itself and the menu says why. Choosing the package again tries it again.

**Languages:** English, Español, Português, Français, 日本語, 한국어 (Korean), 简体中文 (Simplified Chinese), 繁體中文 (Traditional Chinese). Auto follows the phone.

## Local play

Link battles, trades and Max Raid Battles work as on a Switch, with:

- **Phones on the same Wi-Fi:** press Y (the Y-Comm) on each phone and use the game's own local play menus. Local play starts by itself when you press Y and stops 10 minutes after the last time (☰ → Online → **Local play** → **Auto**). To **Invite Others** at a den, press Y once before, or choose **On**. The phones find each other by themselves.
- **Friends anywhere, over a VPN (free, no server):** install a VPN app such as [Tailscale](https://tailscale.com) on each phone and sign in to the same network (the free plan is enough). In ☰ → Online → **Play with friends over a VPN**, enter your friend's address as the VPN app shows it (like `100.101.102.103`); they enter yours. Then play as on the same Wi-Fi.
- **Players anywhere, online (free):** in ☰ → Online → **Play together**, tap **Make a room** and send your friends the invitation; they enter its code under **Join with a code**. In the room, use the Y-Comm (Y) or a den's **Invite Others** as usual: the others in the room are the players nearby. It uses the project's free room server unless you set your own; **Find rooms** lists the open rooms for this game. Works on mobile data too. Anyone can host the server for free on Cloudflare in about 5 minutes ([how](dm/server/cloudflare/README.md)), or on a PC ([dm/server](dm/server/README.md)).

Good to know:

- Everyone needs the same game version, and best the same app version (versions from 12-17 on use a new local play protocol and don't see older ones).
- Mods and cheats stay on in local play if you have them on: it's up to you. Play with the same mods as the others (or none): different game data can desync or crash a link battle, trade or raid.
- Local play uses Wi-Fi or the VPN, never mobile data on its own. Online play works on any connection.
- Anyone on the same Wi-Fi or VPN network can see your game's room, as a Switch nearby could; the game's own link codes and passwords decide who joins. A listed online room can be joined by anyone using the same server: give it a password, or make it **Code only**, to keep it to your friends. Play with people you know: their game sends data that yours reads.
- Nintendo's online services (online trades and battles, ranked play, Mystery Gift over the internet) are not available.
- How it works: [docs/LOCAL_PLAY.md](docs/LOCAL_PLAY.md).

## Mods and cheats

- **Mods:** import a mod `.zip` (`romfs/` file replacements, `exefs/*.pchtxt` patches for 1.3.2) and turn mods on or off in ☰ → Mods. **Order and notes** sets the load order (higher wins), warns when two mods replace the same files, and keeps each mod's readme. If the game crashes with mods on, they are turned off at the next start. When your mods change, any new shaders they bring are translated before the game starts (a short wait, once).
- **Cheats:** add them by hand or import a cheat `.txt` in ☰ → Cheats.

Mods stay separate from the app: nothing from a mod is bundled with it.

## Saves and players

- **Players:** sharing the phone? Add a player for each person on the setup screen, under **Save data** (with two games: **Set up or manage a game**; with one: hold the app icon → **Settings**). Each player gets their own save in both games. Your existing save stays as Player 1, and the app shows who is playing before the game starts.
- **Start over** begins a new game for the current player and keeps the old save as a backup. **Restore the previous save** brings it back.
- **Export / import** your save as a `.zip` from the setup screen. You don't need Android/data access or a reinstall.
- **Save backups** (☰ → Game) keeps a copy from each of the last 8 sessions. Put one back and the game uses it from the next start, and your current save is kept as a backup too.

## Compatibility

1.2's engine was played on a Galaxy S26+ (Snapdragon) in the developer's own build, 1.1 on a Galaxy S25+. Nothing else was tested by us.

| GPU | Driver | Status |
| --- | --- | --- |
| **Adreno 6xx–8xx** (Snapdragon 845 and later) | Qualcomm or Turnip | Plays. Locked 40 fps in the field on Adreno 830. Turnip helps with older Qualcomm drivers (#44). |
| **Mali, Immortalis, PowerVR** | – | Not supported. |
| **Xclipse 540 / 940** | Stock | Earlier crashes fixed (#41, #45). Awaiting reports. |

## Known problems

- Nintendo's online services are not available.
- Wild Area water looks darker than on the Switch.
- Smooth motion is experimental: fast movement can show faint double edges.
- Dynamax crash on some phones (#211): 1.2 fixes the memory failure behind it, but we could not confirm it on an affected phone.
- Occasional short hitches during play.
- If the new renderer misbehaves on your phone, the older engine is still included: ☰ → Performance → Advanced → **Graphics engine** → **Older**, then restart the game. If the game doesn't get far enough to open ☰, add the line `DM_RENDERER=old` to `env.txt` in `Android/data/com.nxnative.pokemonshield/files` (for Sword, in its `0100ABF008968000` folder there) instead. Please also report the problem.

## Reporting a problem

The project is finished, so new reports are no longer worked on. The steps below still help you find out what is wrong on your phone.

Something not working? Start with the [troubleshooting guide](docs/TROUBLESHOOTING.md): fixes by phone type (the Mali and PowerVR parts are for 1.1.16 and are no longer kept up).

**Best way:** when the problem shows, tap the red **BUG CAPTURE** button at the top right of the game (or ☰ → System → **Record a bug**) and keep playing for ten seconds. You can hide the button in ☰ → System. The app writes down the frame times, its log, three pictures and one whole frame, makes a debug report with them in `Download/`, and opens a GitHub issue with your phone, GPU and version filled in. Attach the ZIP there: GitHub cannot add it by itself. No game files or saves are included.

If you cannot do that, open an issue by hand. Give your phone model, GPU, Android version, the graphics driver you use, and the log:

- `Documents/Galar Native/Logs/PokemonSword-log.txt` or `…/PokemonShield-log.txt`
- After a crash, attach `…-log-previous.txt` (the run before). If the Documents folder can't be written, logs go to `Download/`.
- **Easiest:** ☰ → System → **Make a debug report** puts the logs and your phone's GPU and driver details into one ZIP in `Download/` (`PokemonShield-debug-report.zip` or `PokemonSword-…`) and shows where it saved it. No game files or saves are included.
- For a picture problem, ☰ → Performance → Advanced → **Capture a frame** saves the next frame as pictures and notes in `Download/` (a ZIP ending in `frame-capture.zip`). For a slow scene, **Record the frame's passes** saves a file ending in `framegraph.txt` there. Share either one with the debug report.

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
- **[ZeroFG](https://github.com/ZeroFGLabs/ZeroFG)** (Apache-2.0): Smooth motion. **AMD FidelityFX Super Resolution 1** (MIT): the FSR 1 upscaler.
- **[Peanuts Native](https://github.com/igawa6/peanuts-native)** (MIT): the GPU clock floor, the game notification, and ideas such as Play for and splitting a frame into parts.
- **[Snapdragon Game Super Resolution](https://github.com/SnapdragonStudios/snapdragon-gsr)** (Qualcomm, BSD-3-Clause): the SGSR upscaler.
- **[Atmosphère](https://github.com/Atmosphere-NX/Atmosphere)**, **yuzu**: references.
- **SPIRV-Cross**, **CPython**, **capstone**, **LZ4**, **libvpx**, **stb_vorbis**, **Vulkan Headers**, **DejaVu Sans**, **native_app_glue**.

Pokémon, Pokémon Sword and Pokémon Shield are trademarks of Nintendo, Creatures Inc. and GAME FREAK inc. This project is not affiliated with or endorsed by them.
