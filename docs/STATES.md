# Save states

F1 (Back on a pad), Save states: six slots. A state is the whole game between two frames, in `data/slotN.state` (2 to 3.5 MB).
Linux on arm64 and x86-64 only, for now; elsewhere the page isn't there and nothing else changes.

## How

The game is C that calls itself deeper and never comes back, so where it is, is on its C stack. That has to be kept too.

* The game runs like a coroutine on a stack of its own, at 0x1000000000; its memory is at 0x1100000000 (`state_memory`). The
  program is linked without PIE. So every address on that stack means the same in the next process.
* `frame_shown()` calls `state_point()` once a frame. If the menu asked for something, `state_switch()` goes to the program's
  own stack, and there the game's stack is saved or replaced. The sound's thread is idle then.
* `frame_shown()` itself holds nothing but numbers: what it does is in routines apart. A new caller of `state_point()` must do
  the same: no address from malloc, SDL or the system may be in it or above it. With `PILOT` each save looks for such words.
* No stack protector and no pointer authentication: both put something on the stack that differs from start to start.
* Each source file has an `X_state()` that names what it has to keep. The same routine is for saving and loading. **A new static
  variable that the game depends on has to be added there**, and `VERSION` in state.c raised if the program's code can stay the same.
* Films are not kept but read again from the disc, from the last whole picture on. What effects sound like ("Effects at
  once: All") is made again unless the same sounds are loaded; until then, some seconds, the driver plays them, as at a stage's start.
  The echo and rumble begin anew.
* Settings are the player's, not the state's.

## What is refused

A file has a version, a sum of the program's code, one of the disc (its files and 1ST.BIN), its size and a CRC. All of it is
checked before the game is touched. **A state only works with the very same program**: an update makes old ones "Other version".
That is the price of keeping the stack. The normal saves don't have it. As a state has addresses in it, load only your own.

## The normal saves

They are no part of a state. After loading, the game's memory is older than its save (.bup). If it then saves, `backup.c` puts
both together: the ten best scores of both, every navigator won with, the better level of each, all words. Once the game reads the
save itself (title), it is as before.

## Tests

`-DPILOT=ON`: `--states s1000:0,l1400:0` saves at frame 1000 in slot 0 and loads it at 1400, `--hash 1` gives a sum of the game's
memory for each frame: after loading they have to be the same as without. `tests/saves.c` is for the normal saves.
