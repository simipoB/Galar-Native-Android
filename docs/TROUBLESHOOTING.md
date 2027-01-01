# Troubleshooting Galar Native

What to do when Pokémon Sword and Shield doesn't start, looks wrong or runs badly on your phone. Written for Galar Native **1.1.15**.

Try this page before you [open an issue](https://github.com/simipoB/Galar-Native-Android/issues). Work through **First steps** before anything else, then find your phone's graphics chip below.

## Which graphics chip does my phone have?

What matters most is the **GPU**, not the phone's brand. Look up your phone's processor:

| Processor | GPU | Section |
| --- | --- | --- |
| Qualcomm Snapdragon | Adreno | [Adreno](#adreno-snapdragon) |
| MediaTek Dimensity / Helio, Google Tensor G1–G4, Samsung Exynos 1380 / 1330 and older | Mali or Immortalis | [Mali](#mali-mediatek-dimensity--helio-google-tensor-g1g4-older-exynos) |
| Samsung Exynos 2200, 2400, 1480, 1580 and newer | Xclipse | [Xclipse](#xclipse-samsung-exynos) |
| Some MediaTek Dimensity (7060 and others), Google Tensor G5 | PowerVR | [PowerVR](#powervr-some-dimensity-google-tensor-g5) |

In the game, ☰ → Display → **Performance overlay** shows your GPU's name at the top of the screen.

## First steps (every phone)

1. **Restart the game:** ☰ → System → **Restart the game**. Settings marked "next start" only apply after this.
2. **Graphics on Auto:** ☰ → Performance → Graphics → **Auto**. Auto rates your phone and picks settings to match.
3. **Turn mods off:** ☰ → Mods. If the game crashes with mods on, they are turned off at the next start, but turn them off yourself while you look for a problem.
4. **Free memory:** close other apps, especially games and browsers. 8 GB of RAM or more is best.
5. **Battery saver off:** Android's battery saver slows the phone down. The app tells you when it is on at start.
6. **Keep the app up to date:** ☰ → About → Updates. It only installs the official build.
7. **Use the phone's own graphics driver first.** Change it only when a section below says so.

## Setup problems

| Problem | What to try |
| --- | --- |
| Setup says the version is wrong | Setup reads the version from your ExeFS. If it says the update is missing, dump the game again with **update 1.3.2** applied. |
| Not enough space | Setup needs room for a copy of the game. Free some space, or let setup move the files into the app when it offers to. |
| Setup is very slow | Normal on many phones: shaders are prepared once, before you play. Keep the phone plugged in with the setup screen open. Don't switch apps for long. |
| Setup stopped part-way | Open the app and run setup again. Your saves are kept. |
| "Unofficial build" | You installed an APK from somewhere else. Official releases come only from this repository's Releases page and are signed with `a5f49b44…`. |

## Performance settings

All under ☰ → Performance.

| Setting | When to change it |
| --- | --- |
| Graphics | Auto, High, Low, Adaptive, Lowest. Start with **Auto**. If the game is slow or the phone gets hot, try **Low**, then **Lowest**. |
| Mode | **Performance** draws the 3D at 720p and runs cooler. |
| 3D render scale | Lower it (35–100 %) for more speed. Text and menus stay sharp. |
| Frame rate | **30** is the steadiest. 40 and 60 need a fast phone. |
| Shadows | **Normal** looks best. **Low** and **Lowest** are faster but make shadows blocky up close, for example dark squares on hair. |
| Draw distance | Lower it (down to 50 %) if the Wild Area is slow. |
| Textures | **Half** uses less memory. Try it if the game closes on phones with 6–8 GB of RAM. |
| Power | **Battery saver** keeps the phone cooler on long sessions. |

Turn on ☰ → Display → **Performance overlay** to see the frame rate, temperature, GPU and free memory while you change settings.

## By phone type

### Adreno (Snapdragon)

Adreno is the best-supported GPU.

| Problem | What to try |
| --- | --- |
| The game closes at start, or the screen stays black | Try the **Turnip** driver (☰ → System → Graphics driver). It helps phones with older Qualcomm drivers. |
| Setup takes hours | Normal on Snapdragon 865 and older: the shader step is slow on those chips. Keep the phone plugged in with the setup screen open. |
| Too slow for 30 fps on a Snapdragon 4 or 6 series | These chips are limited by their CPU. Use Graphics **Lowest** and Frame rate **30**. |

### Mali (MediaTek Dimensity / Helio, Google Tensor G1–G4, older Exynos)

Arm's own Mali driver causes most Mali problems. The **PanVK** driver is the usual fix. Drivers are downloaded separately and installed from ☰ → System → Graphics driver, or from the setup screen's *Change the driver* link if the game won't start at all.

| Problem | What to try |
| --- | --- |
| White screen, or the game closes a few frames in | Use **PanVK** (☰ → System → Graphics driver, or *Change the driver* on the setup screen). Newer Malis (G610, G615, G710, G715, G720, Immortalis G925) work best with **faux123's PanVK**; older ones (G52, G57, G68, G77, G78) with **FristOneRR's PanVK**, which the app suggests itself. |
| Patches of the scene missing after you move to a new area | Fixed in 1.1.13. Update the app (☰ → About → Updates). |
| Slow on Dimensity 7300 / 7400 (Mali-G615 MC2) | These phones are limited by their CPU, not the GPU. Use Graphics **Lowest** and Frame rate **30**. Lower settings won't fix this completely. |
| Graphics glitches and flashing on a Pixel 6a (Tensor G1) | Try PanVK, and Graphics **Low**. |

### Xclipse (Samsung Exynos)

Use the phone's own driver: Turnip and PanVK don't run on Xclipse.

| Problem | What to try |
| --- | --- |
| Max Raid Battles close the game (Exynos 1480, Galaxy A55) | A known problem (#115). Save before a raid. |
| Crashes or lag after a One UI update (Exynos 2400e, Galaxy S24 FE) | Try Graphics **Low** and Textures **Half**. |

### PowerVR (some Dimensity, Google Tensor G5)

| Problem | What to try |
| --- | --- |
| The game closes within 30 seconds (Dimensity 7060 and others with PowerVR BXM) | Update to 1.1.13: textures are now loaded when they're first needed, which avoids a crash in the phone's driver. Use the **phone's own driver**, not Turnip or PanVK. |
| Well below 30 fps on a Pixel 10 (Tensor G5) | The GPU is the limit. Use Graphics **Lowest** and Mode **Performance**. |

## By symptom (any phone)

| Problem | What to try |
| --- | --- |
| The game closes at start | Restart once. Then turn mods off. Then try Graphics **Low** and Textures **Half**. Then see your GPU's section for a driver to try. |
| White or black screen | See your GPU's section: on Mali this is the phone's own driver, and PanVK fixes it. On Adreno, try Turnip. |
| Slow or stuttering | Graphics **Low**, Frame rate **30**, a lower 3D render scale. Close other apps. A hot phone slows down, so let it cool. |
| The phone gets hot | Frame rate **30**, Mode **Performance**, and Power → **Battery saver** where the game has it. Take the case off while playing. |
| Short hitches the first time you see something | Normal: the phone prepares new graphics once. They become rarer as you play. |
| Sound crackles | Close other apps. Turn off Android's battery saver. |
| Touch sticks feel off | ☰ → Controls → Touch controls → Sticks → **Floating** puts the stick wherever your thumb lands. |
| A controller isn't recognised | Connect it before starting the game. Hold **−** and **+** together for 1 second to open ☰ from the controller. |
| The game pauses during a call | Intended: the game and its sound pause while a call rings or is on. |
| Lost progress | ☰ → Saves, or the setup screen's **Save data**: export your save as a `.zip` regularly. **Start over** always keeps the old save as a backup. |

## Game-specific problems

| Problem | What to try |
| --- | --- |
| Dynamax closes the game on some phones | A known problem (#211). Save before Max Raid Battles and gym battles. |
| Wild Area water looks darker than on the Switch | A known difference. Nothing to fix on your side. |
| Local play (link battles, trades, Max Raids) is not offered | It starts by itself when you press Y (☰ → Online → **Local play** → **Auto**). Before **Invite Others** at a den, press Y once, or choose **On**. Everyone needs the same game version, and best the same app version and the same mods. |
| A DLC area is missing | Run setup again and choose the DLC `.nsp` files together with the base game and the 1.3.2 update. Setup unpacks the DLC itself. |

## Mods and cheats

- Mods must be made for **Pokémon Sword and Shield 1.3.2**. A mod for another version can stop the game at its first screen or crash it.
- If the game crashes with mods on, they are turned off at the next start. Turn them back on one at a time to find the one that causes it.
- ☰ → Mods → **Order and notes** warns when two mods replace the same files. The one higher in the list wins.
- Cheats are added in ☰ → Cheats. A cheat for another game version can crash the game: remove it if problems start after adding one.

## The older engine

If the picture is wrong or the game crashes with the new renderer and nothing above helps, the older engine is still included: ☰ → Performance → **Graphics engine** → **Older**, then restart the game. **Auto** goes back. If the game doesn't get far enough to open ☰, add the line `DM_RENDERER=old` to `env.txt` in `Android/data/com.nxnative.pokemonshield/files` (for Sword, in its `0100ABF008968000` folder there) and restart the game; remove the line to go back. The app also switches by itself on phones where the new renderer can't run.

## If nothing helps

☰ → System → **Make a debug report** saves your logs and your phone's GPU and driver details in one ZIP in `Download/` (`PokemonShield-debug-report.zip` or `PokemonSword-…`), and the app shows where it saved it. It contains no game files or saves. Give it to someone helping you, for example in a community thread about Galar Native.

The logs are also in `Documents/Galar Native/Logs/` (`PokemonShield-log.txt` or `PokemonSword-log.txt`). After a crash, the `…-log-previous.txt` file is the run that crashed.

Never share your game files, keys or firmware.
