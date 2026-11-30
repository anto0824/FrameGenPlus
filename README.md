# LPZ Framegen for GTA VI (PS5) — anto0824 fork

Frame generation for **Grand Theft Auto VI** on a jailbroken **base PS5**: the game runs at 30 FPS and LPZ Framegen inserts a generated frame between every two real ones, so the TV gets **60 frames per second**.

This is a fork of [LPZ Framegen](https://github.com/Lilpez/LPZ-Framegen) by **Lilpez**, based on its **v1.2-test** build. The frame generation itself (MihawkGen + Guard) is unchanged. The fork adds a more reliable start, HDR support, a new in-game menu and a few quality-of-life features.

![The new LPZ Framegen menu](assets/menu_fork.png)

## What's new compared to LPZ Framegen v1.2-test

### More reliable start
- **Waits for the game to finish loading.** In v1.2-test, frame generation could give up during the loading screen (the textures there are 2304x1312 instead of 2304x1296), and the shortcuts then did nothing. It now waits for the real textures.
- **Start delay:** LPZ waits **30 seconds** after GTA VI opens before it starts, so the game (and tools such as ShadowMount) can settle. You can change the delay (see [Files and settings](#files-and-settings)).
- **Retries:** if the game isn't ready after the delay, LPZ keeps looking for about 3 more minutes instead of stopping.
- **Stops when you close the game:** nothing from LPZ keeps running on the PS5 after GTA VI closes.

### Notifications at every step
You always know what LPZ is doing, including when something fails (see [Notifications](#notifications)). Notifications use the same system as [BackPork](https://github.com/BestPig/BackPork).

### HDR support
Frame generation also works with **HDR on**. This comes from [Pull Request #12](https://github.com/Lilpez/LPZ-Framegen/pull/12) by **Darkatek7**. The same change moves the memory LPZ borrows inside the game, so it no longer conflicts with other game patches.

### New in-game menu
- Clean blue panel on the **right** of the screen.
- Page name, version and position counter (for example `2/6`).
- Icons, `<` `>` arrows on the selected setting, `>` on submenus.
- Credits in the footer.

### FPS counter
- The original look, without the labels: just **two numbers** at the top left.
- **Color option** in the menu: Default (white / green), Orange, White, Black, Blue, Red or Green.

![FPS counter colors](assets/fps_counter.png)

*White (top): frames the game renders. Green (bottom): frames on screen with frame generation. With Black, the background turns light so the numbers stay readable.*

## Requirements

| | |
| --- | --- |
| Console | **Base PS5** (Fat or Slim), jailbroken. **PS5 Pro is not supported.** |
| Homebrew | **kstuff**, **elfldr** listening on port **9021**, and **PS5 Payload Manager** to load payloads. |
| Game | GTA VI **PPSA38500, version 01.002.001**. Other regions or versions will most likely not work. |
| Display | A 60 Hz TV or monitor, **SDR or HDR**. |

**Do not run another FPS unlocker** at the same time: LPZ Framegen applies the game settings it needs by itself.

## Installation

1. Download `install/payload/lpz_framegen.elf` from this repository.
2. In **PS5 Payload Manager**, add it as a local payload and enable autoload. Put it **after** kstuff and elfldr. If you had another LPZ Framegen build, replace it with this one.
3. **Restart the PS5.**
4. **Start GTA VI** and load your save. Always start the game *after* LPZ Framegen is loaded, and **within 10 minutes** of loading it (see [Known limitations](#known-limitations)).

You will see *"GTA VI detected. Setting up 60 FPS in 30 s"*, then *"injected. 60 FPS is on"* (or *"…starts when the game finishes loading"*).

## Using it

| Shortcut (hold) | Action |
| --- | --- |
| **L1 + R1 + Right** | Open / close the menu |
| **L1 + R1 + Left** | Turn frame generation on / off |

Both shortcuts can be changed in **Advanced settings**. Frame generation pauses while the menu is open.

**Main menu**

| Option | What it does |
| --- | --- |
| Frame generation | On / Off |
| Preset | *Balanced* (default, smoothest), *Responsive* (less input delay), or *Custom* (shown when you change something in Advanced settings) |
| FPS counter | Show the two numbers at the top left |
| FPS counter color | Default, Orange, White, Black, Blue, Red, Green |
| Advanced settings | Opens the advanced page |
| Save and close | Saves your settings and closes the menu |

**Advanced settings**

| Option | What it does |
| --- | --- |
| Render resolution | The game's internal resolution. **60% is the tested value.** Applies the next time the game starts. |
| Sharpness | Sharpening of the final image: Off, then 1 (soft) to 6 (strong). Default 4. |
| Latency vs smoothness | *Smoother* (frame queue of 3), *Lower lag* (2) or *Unlimited*. |
| Menu shortcut / On-off shortcut | Change the button combinations. |

## Notifications

| When | Notification |
| --- | --- |
| The payload loads | *LPZ Framegen loaded. Start GTA VI to play at 60 FPS* |
| GTA VI is detected | *GTA VI detected. Setting up 60 FPS in 30 s* |
| LPZ starts working in the game | *initializing in game...* |
| It worked | *injected. 60 FPS is on* (or *…starts when the game finishes loading*) |
| It failed | *injection failed. Close GTA VI and open it again* |
| You close the game | *GTA VI closed. LPZ stopped* |

## Files and settings

Everything lives in `/data/lpz/` on the PS5.

| File | Purpose |
| --- | --- |
| `config.txt` | Your settings, saved by the menu. Two lines you may edit by hand: `cor_fps=` (counter color, 0 to 6) and `hdr=` (`hdr=0` turns frame generation off when the game runs in HDR). |
| `delay.txt` | *Optional.* Start delay in seconds, a single number from 5 to 300 (default 30). Read every time the game starts, no restart needed. |
| `keep_running` | *Optional, empty file.* Keeps LPZ loaded after you close the game, so it works again the next time without reloading the payload. |
| `mihawk.txt`, `auto.txt`, `boot3.txt` | Logs. Send them when you report a problem. |

**To play again after closing the game:** LPZ stops when GTA VI closes, so load the payload again (Payload Manager or a restart), or create `keep_running`.

**To check that this fork is running:** `mihawk.txt` contains the line `patch espera-carregamento` while the game is loading.

## Troubleshooting

| Problem | What to do |
| --- | --- |
| *injection failed* | Close GTA VI and open it again. If it keeps happening, send `mihawk.txt` and `auto.txt`. |
| Nothing happens when you open GTA VI | The game was probably opened more than 10 minutes after LPZ was loaded. Restart the PS5 and open the game sooner. |
| Problems only with HDR on | Add `hdr=0` to `config.txt`: LPZ then leaves the game alone while HDR is on. |
| The game crashed in a mode | On the next start LPZ switches back to *Balanced* by itself and tells you. |
| *another game patch uses the same memory* | Another game patch is installed. Remove it and restart the game. |

## Known limitations

- `boot3` waits **10 minutes** for the game after the payload loads. If you open GTA VI later, LPZ can't prepare it: restart the PS5.
- In HDR, the menu and the FPS counter use full HDR brightness, so they can look very bright.
- **Hair** can still look a little soft or doubled in motion, because the game gives no motion vectors for it.

## Uninstall

Remove LPZ Framegen from PS5 Payload Manager and delete the `/data/lpz/` folder.

## Building from source

Linux, with the [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk) (tested with v0.50):

```sh
PS5_PAYLOAD_SDK=/path/to/ps5-payload-sdk ./source/build_fork.sh
```

This builds `boot3`, the injector and the launcher, and writes `install/payload/lpz_framegen.elf`. `boot3`'s game routine is generated by `source/boot3/mkcave3.py` (clang and llvm-objcopy).

The menu and counter shaders (`source/mihawk/menu.comp`, `overlay.comp`) are compiled for gfx1030 with glslang and Mesa RADV (`source/shaders/radvc.py`). Their GPU code is stored in `source/lsfg/lsfg_pipe_mg.h`. Change the shaders one at a time and test each change on the console: a bad shader freezes the PS5.

## Credits and license

- **LPZ Framegen** by **Lilpez**: [github.com/Lilpez/LPZ-Framegen](https://github.com/Lilpez/LPZ-Framegen). This fork is by **anto0824**.
- **HDR support** and the safer memory layout: [Pull Request #12](https://github.com/Lilpez/LPZ-Framegen/pull/12) by **Darkatek7**.
- **MihawkGen** neural frame generation by **Mihawk**: [github.com/mihawk-99/PS5_MihawkGen](https://github.com/mihawk-99/PS5_MihawkGen).
- Notification method from [BackPork](https://github.com/BestPig/BackPork) by **BestPig**.
- Game patch locations as documented by the [GTA VI FPS Unlocker](https://github.com/leomars32012-cyber/ps5-fpsunlocker-gta6-Experimental) project by **leomars32012-cyber**.
- Built with the **ps5-payload-sdk**.

Released under the **GNU General Public License v3.0 or later** (see `LICENSE`), like the original. No warranty: use at your own risk.
