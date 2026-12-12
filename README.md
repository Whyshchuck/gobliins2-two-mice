# Gobliins 2 – two players, two mice

Two players at one computer, each with a mouse and a goblin of their own, both on the same screen at the same time.

![Two players at once: Fingus with the yellow pointer, Winkle with the blue one](demo.gif)

## How to play

1. Download `gobliins2-two-mice.zip` from [Releases](../../releases) and unpack it anywhere.
2. Copy your own copy of Gobliins 2 into the folder `game` (`INTRO.STK` and the files that came with it).
3. Plug in two mice and start `Gobliins 2 - 2 players.exe`.

The game is not included. Windows only for now.

## How it plays

- The first mouse to click is player one: Fingus, the yellow pointer. The second mouse to click is player two: Winkle, the blue pointer. (That second mouse's first click only says "I am here".)
- Each pointer gives orders to its own goblin, and both goblins can be busy at once. Everything else is the game as it always was: the left button to walk and do things, the right button for what your goblin carries.
- The line of text at the bottom follows the pointer that moved or clicked last.
- The goblins leave a screen together, as they always did: when one of them takes an exit, the other comes along.
- Where the game leaves only one goblin to play, both mice lead him.
- The game's own menus, the inventory and the dialogs take a click from either mouse. `Escape` skips the intro.
- The game starts in a window; `Alt+Enter` gives it the whole screen and back. `Alt+Tab` or the Windows key hands the mouse back to the system.
- With one mouse only it is the plain game, played the usual way.

## Known rough edges

This is new. So far it was tried on the first screen of the English floppy edition: walking both goblins at once, the inventory, the two pointers. The rest of the game, saving and loading, and the screens with one goblin or a third character were not played through yet.

## How it works

It is a patched [ScummVM](https://www.scummvm.org). The game knows one pointer and one goblin in charge; the patch reads the two mice directly from the devices, draws a pointer for each, and whoever moves or clicks gets the game's pointer and their own goblin for that moment, the way a click on a goblin would hand them over.

- The patched ScummVM: **[Whyshchuck/scummvm](https://github.com/Whyshchuck/scummvm/tree/gob2-two-mice)**, branch `gob2-two-mice` (everything is in `engines/gob/twomice*`).
- This repository: the program that starts the game (`starter/`), the text that goes into the package (`package/`) and the script that builds it all (`build.sh`).

## Building it yourself

With [MSYS2](https://www.msys2.org) (MinGW 64-bit: `gcc`, `make`, `SDL2`):

```
git clone -b gob2-two-mice https://github.com/Whyshchuck/scummvm
bash build.sh
```

The package ends up in `out/gobliins2-two-mice`.

## See also

[Day of the Tentacle in split screen for two players](https://github.com/Whyshchuck/dott-split-screen), made the same way.

Gobliins 2 is © Coktel Vision. This is a fan project, not connected with them or with the ScummVM team. The code here is under the GNU General Public License, version 3 or later, as ScummVM is.
