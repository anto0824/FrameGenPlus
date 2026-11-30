# LPZ Framegen — "wait for load" fix

A fork of [Lilpez/LPZ-Framegen](https://github.com/Lilpez/LPZ-Framegen), based on the **v1.2-test** build.

## Who is this for?

Use this build if you are on **v1.2-test** and frame generation never starts: the shortcuts
(L1+R1+Right, L1+R1+Left) do nothing, and `/data/lpz/mihawk.txt` ends with:

```
vetores do jogo: texturas fora do previsto (2304x1312)
...
parada: stage=9 ... gerados=0
```

With this fix, LPZ waits for the game to finish loading instead of giving up.
It also works when ShadowMount applies a backport at launch, which makes the game slower to start.

## New in-game menu

![LPZ Framegen menu](assets/menu_fork.png)

- Cleaner, blue menu shown on the **right** of the screen
- Big title, page name, version and position counter (for example `2/5`)
- Icons, `<` `>` arrows on the selected setting, `>` on submenus
- Same shortcuts as before: hold **L1 + R1 + Right** to open or close it

## FPS counter

Same look as the original, without the labels: two numbers at the top left.

- White: frames the game renders
- Green: frames on screen with frame generation

Turn it on in the menu (**FPS counter**) and pick a color (**FPS counter color**): Default (white / green), orange, white, black, blue, red or green.

![FPS counter](assets/fps_counter.png)

## HDR

Frame generation now also works with **HDR on** (from Pull Request #12 by Darkatek7).
To turn frame generation off when the game runs in HDR, put `hdr=0` in `/data/lpz/config.txt`.

## Requirements

Same as the original:

- Base PS5 (not Pro), jailbroken, with kstuff, elfldr and PS5 Payload Manager
- GTA VI **PPSA38500, version 01.002.001**

## Install

1. Download `install/payload/lpz_framegen.elf` from this repo.
2. In PS5 Payload Manager, replace your old `lpz_framegen.elf` with this one. Keep it in the autoload list **after** kstuff and elfldr.
3. **Restart the PS5.**
4. Start GTA VI and load your save. You should see *"60 FPS starts when the game finishes loading"*, then *"ready - frame generation ON"*.

### Notifications

| When | Notification |
| --- | --- |
| The payload loads | *LPZ Framegen loaded. Start GTA VI to play at 60 FPS* |
| GTA VI is detected | *GTA VI detected. Setting up 60 FPS in 30 s* |
| LPZ starts working in the game | *initializing in game...* |
| Injection worked | *injected. 60 FPS is on* (or *...starts when the game finishes loading*) |
| Injection failed | *injection failed. Close GTA VI and open it again* |

### Start delay

LPZ waits **30 seconds** after GTA VI opens before it starts, so the game (and ShadowMount) can settle.
To change it, create `/data/lpz/delay.txt` containing a number of seconds between 5 and 300, for example `60`.
If the game still isn't ready after that, LPZ keeps looking for up to about 3 more minutes.

### When you close GTA VI

LPZ stops completely when you close the game (notification *GTA VI closed. LPZ stopped*). Nothing keeps running on the PS5.
To play with LPZ again, load the payload again (Payload Manager or a restart).
To keep LPZ loaded between sessions instead, create an empty file `/data/lpz/keep_running`.

### Check the log

To check that the new build is running, look for this line in `/data/lpz/mihawk.txt`:

```
patch espera-carregamento
```

## Going back

Put your old `lpz_framegen.elf` back in PS5 Payload Manager and restart the PS5.

## Credits

All credit for LPZ Framegen goes to **Lilpez**. This fork changes the injector (`source/mihawk`), the launcher (`source/auto`), `boot3` and the menu and counter shaders.
HDR support comes from [Pull Request #12](https://github.com/Lilpez/LPZ-Framegen/pull/12) by Darkatek7.
Notifications use the same system as [BackPork](https://github.com/BestPig/BackPork) by BestPig.
License: GPL-3.0.
