# Save states

F1 (Back on a pad), Save states: six slots. A state is the whole game between two frames, in `data/slotN.state` (2 to 3.5 MB).
Windows, Linux, Android and the New 3DS (there by `port/n3ds/src/state_n3ds.c`, with smaller, packed files). A program built with Visual C++ or for 32 bits doesn't have the page; nothing else is different there.

## How

The game is C that calls itself deeper and never comes back, so where it is, is on its C stack. That has to be kept too.

* The game runs like a coroutine on a stack of its own, at 0x1000000000; its memory is at 0x1100000000 (`state_memory`).
* What needs the system runs on the program's own stack: `state_host()`. That is each frame's picture, menu, input and sound, the
  normal saves, and error messages. So nothing of theirs is on the game's stack when it is saved, and Android's Java, which
  looks where the stack is, is content. **New code that the game calls and that uses files, the window, the graphics card or the pad has to
  go that way as well.**
* The system puts the program somewhere else each time. A state has where it was, and after loading, what on the stack points into
  the program is moved (`move_stack`). Only the stack may have such addresses: with `PILOT` each save says so if another piece has.
* `state_switch()` is a few lines of assembly for arm64, x86-64 and Windows, which also wants to know where the stack is.
* No stack protector and no pointer authentication: both put something on the stack that differs from start to start.
* Each source file has an `X_state()` that names what it has to keep. The same routine is for saving and loading. **A new static
  variable that the game depends on has to be added there**, and `VERSION` in state.c raised if the program's code can stay the same.
* Films are not kept but read again from the disc, from the last whole picture on. What effects sound like ("Effects at
  once: All") is made again unless the same sounds are loaded; until then, some seconds, the driver plays them, as at a stage's start.
  The echo and rumble begin anew.
* Settings are the player's, not the state's.

## What is refused

A file has a version, a sum of the program, one of the disc (its files and 1ST.BIN), its size and a CRC. All of it is
checked before the game is touched. **A state only works with the very same program**: an update makes old ones "Other version".
That is the price of keeping the stack. The normal saves don't have it. As a state has addresses in it, load only your own.

## The normal saves

They are no part of a state. After loading, the game's memory is older than its save (.bup). If it then saves, `backup.c` puts
both together: the ten best scores of both, every navigator won with, the better level of each, all words. Once the game reads the
save itself (title), it is as before.

## Tests

`-DPILOT=ON`: `--states s1000:0,l1400:0` saves at frame 1000 in slot 0 and loads it at 1400, `--hash 1` gives a sum of the game's
memory for each frame: after loading they have to be the same as without. `tests/saves.c` is for the normal saves.
