# BF2GraphicsFix

[Português](README.pt-BR.md)

Fixes a Battlefield 2 (1.50) bug: after you log out and log in again, the graphics drop to a lower preset, as if everything were set to Low, even though your video settings have not changed.

| After logout and login (bug) | Normal graphics |
| --- | --- |
| ![Runway without markings](images/runway-bug.jpg) | ![Runway with markings](images/runway-normal.jpg) |
| ![Helipad without markings](images/helipad-bug.jpg) | ![Helipad with markings](images/helipad-normal.jpg) |

## How to use

1. Close the game and BF2Hub.
2. Download `BF2GraphicsFix-2.1.zip` from this repository's **Releases** page and extract it.
3. Put `BF2GraphicsFix.exe` in your Battlefield 2 folder, next to `BF2.exe`, and run it.
4. Click **Yes** (Sim) and accept the administrator prompt if Windows shows one.

The program's messages are in Portuguese. It saves a copy named `BF2.exe.backup-graphicsfix` before changing anything. To undo the fix, run it again and click **Yes**.

## Before you use it online

- The fix changes the hash of `BF2.exe`. How BF2Hub, PunkBuster or ranked servers react is unknown. Use it at your own risk.
- If you want to revert the BF2Hub patch, undo this fix first.
- The program is not signed and it modifies another program, so antivirus software may flag it. The full source is in [`source`](source).

## What causes the bug

On login, the game first sends an auto-detected quality preset to the renderer, then loads your `Video.con`. `VideoSettings::apply` compares those settings with the last ones applied, not with what the renderer holds. On the second login they are equal, so it returns without sending them, and the renderer stays on the preset.

The fix removes that early return:

| Virtual address | File offset | Original | Fixed |
| --- | --- | --- | --- |
| `4B281D` | `B1C1D` | `74 33` (`je`) | `90 90` (`nop nop`) |

The program checks the surrounding code first and refuses any file that does not match.

## Contents

- [`source`](source): source code. Build with MinGW-w64 by running `build.sh`.
- [`openbf2`](openbf2): equivalent source patch for [OpenBF2](https://github.com/B2BF/OpenBF2), made against commit `9fe4d7c`. Not yet tested in game.
- [`docs`](docs): full bug report in English and Portuguese.

SHA-256 of `BF2GraphicsFix.exe` 2.1: `86aa4171961438098d0ce93bd4fd6e678d296e46558793054aaa02fb4fcb97c1`

## Credits

The addresses came from the OpenBF2 project's source and were checked against a real `BF2.exe`. The analysis and code were produced with AI assistance (Claude).

Unofficial project, not affiliated with EA, DICE, BF2Hub or OpenBF2. No game files are included.
