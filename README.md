# BF2GraphicsFix

[Português](README.pt-BR.md)

Fixes a Battlefield 2 (1.50) bug: after you log out and log in again, the graphics drop to a lower preset, as if everything were set to Low, even though your video settings have not changed.

| After logout and login (bug) | Normal graphics |
| --- | --- |
| ![Runway without markings](images/runway-bug.jpg) | ![Runway with markings](images/runway-normal.jpg) |
| ![Helipad without markings](images/helipad-bug.jpg) | ![Helipad with markings](images/helipad-normal.jpg) |

## How to use

1. Close the game and BF2Hub.
2. If you used version 2.1 of this fix, run `BF2GraphicsFix.exe` again and click **Yes** (Sim) to undo it.
3. Download `BF2GraphicsFix-3.0.zip` from this repository's **Releases** page and extract it.
4. Copy `dinput8.dll` to your Battlefield 2 folder, next to `BF2.exe`. If a `dinput8.dll` is already there, stop: it belongs to another mod and must not be replaced.
5. Start the game as usual.

To remove the fix, delete that `dinput8.dll` from the game folder.

The game loads the DLL by itself. It applies the fix in memory only, so no window opens and `BF2.exe` is not changed. DirectInput calls are passed on to the original Windows `dinput8.dll`.

## Before you use it online

- An anti-cheat system may object to a DLL that changes the game in memory. How PunkBuster or ranked servers react is unknown. Use it at your own risk.
- The DLL is not signed, so antivirus software may flag it. The full source is in [`source-dll`](source-dll).

### About version 2.1

Version 2.1 writes the fix permanently into `BF2.exe`. The BF2Hub Client then reports "Unknown file version" and the game cannot be started from it, although starting `BF2.exe` directly still works. Version 3.0 is recommended instead.

## What causes the bug

On login, the game first sends an auto-detected quality preset to the renderer, then loads your `Video.con`. `VideoSettings::apply` compares those settings with the last ones applied, not with what the renderer holds. On the second login they are equal, so it returns without sending them, and the renderer stays on the preset.

The fix removes that early return:

| Virtual address | File offset | Original | Fixed |
| --- | --- | --- | --- |
| `4B281D` | `B1C1D` | `74 33` (`je`) | `90 90` (`nop nop`) |

Both versions check the surrounding code first and change nothing if it does not match.

## Contents

- [`source-dll`](source-dll): source code of version 3.0 (`dinput8.dll`). Build with MinGW-w64 by running `build.sh`.
- [`source`](source): source code of version 2.1 (permanent patcher).
- [`openbf2`](openbf2): equivalent source patch for [OpenBF2](https://github.com/B2BF/OpenBF2), made against commit `9fe4d7c`. Not yet tested in game.
- [`docs`](docs): full bug report in English and Portuguese.

SHA-256 of `dinput8.dll` 3.0: `d40f0697e1a263c98d290c3b57f7ac194b0f9e1fe5856beccb90f0500a9eafd7`

## Credits

The addresses came from the OpenBF2 project's source and were checked against a real `BF2.exe`. The analysis and code were produced with AI assistance (Claude).

Unofficial project, not affiliated with EA, DICE, BF2Hub or OpenBF2. No game files are included.
