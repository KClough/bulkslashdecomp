# The port

`port/` turns the matched C into a program for today's computers, with SDL3 and its GPU interface (Vulkan).

## Building
Needs Python 3 with `pycparser`, CMake 3.20, a C compiler, and your disc set up as in the README.
```
python tools/build.py
python port/tools/translate.py
cmake -S port -B build/port
cmake --build build/port --config Release
```
CMake uses an installed SDL3, or fetches 3.2.20 and changes a line of it (`port/sdl_patch.cmake`): without that, the picture
can be black when SDL moves things in the card's memory. `-DCMAKE_DISABLE_FIND_PACKAGE_SDL3=ON` always fetches it. The Windows program is made on Linux with MinGW:
```
cmake -S port -B build/win -DCMAKE_TOOLCHAIN_FILE=port/mingw.cmake
cmake --build build/win
```
It is a single `bulkslash.exe` without a console window, that needs nothing but a graphics driver with Vulkan. The code is
meant to build with Visual Studio too, but that wasn't tried.

`python3 port/tools/package.py` makes both downloads in `build/release/`, with `port/README.txt` and the licenses. The Linux
program is built in Docker in Valve's Steam Runtime 3, with glibc 2.31: one built on a new system doesn't start on an older
one. SDL is in both programs, and loads what there is of X11, Wayland, PipeWire, PulseAudio and ALSA by itself; the script
stops if a program needs any library that a player may not have. The version is in `port/CMakeLists.txt`.

**Android** (`port/android`, arm64, Android 11 or newer): `python3 port/tools/package.py android` needs git, a JDK of 17 or newer
and `ANDROID_HOME` with NDK 28.2.13676358 and CMake 3.31.6. It fetches SDL and libadrenotools into `build/release/android`, puts
the changes in `port/android/sdl` into SDL and starts Gradle. Run `translate.py` first. Without `port/android/keystore.properties`
it makes the test app (`….bulkslash.test`, with a key of this computer: one from another computer can't replace it). It is SDL
3.4.16 there, not 3.2.20: with 3.2 the game can't go on once Android took its window away.
- `pace.c` uses the graphics chip's own clock there (`port/android/sdl/4-card-time.patch`): on Android the chip's work may also
  wait for the display to give a picture back, which fences can't tell from a slow chip. "chip" in performance.txt is that clock,
  "card" the fences. In stages that need it Adreno chips are asked for full speed ("GPU at full speed", F1, Android).
- A check inside the stages needs `--keys` that go through the briefing (`a` every 40 frames from 700 on); the test's
  output then says "starts stage". Without it nothing but menus was compared.
- Phones have shaders of their own: `_lean`, `_anew` (with "Drawn" textures) and `_sky`, from the same files. In them what looks
  up a dot is written once, in a loop, and nothing is kept in an array: both made the PC's shader several times slower there.
  They draw the same as the PC's, but for a few dots.
- With "Drawn", phones work out the edges in a stage once for each dot of the artwork (`_dots`, `edges.frag`), not for each of the screen;
  `_kept` then only looks them up. `can_keep()` in render.c says for which stage's layers that is right; everything else is drawn by
  `_anew`. The ground's dots go around in a window of 1024x1024, enough for all that isn't smaller than a dot of the screen;
  VDP1's pictures are put on a sheet for each of the game's frames. On an Adreno 740 a picture
  of 720 lines went from 31.1 to 9.4 ms.
- Phones read the Saturn's memory from textures (`saturn.glsl`), not from buffers as the PC does. By Arm's compiler that is far less
  work for Mali; on an Adreno 740 it made no difference. There the arithmetic of the edges took the time (20 of 33 ms at 720 lines,
  with both drivers), not the look-ups.
- Ambient occlusion is worked out at 360 lines on phones, not 540.
- The menus go the same way as the stages; the title is 640x448 (`vdp2_size`, not `screen_width`), so its layers have a layout of their own.
- A phone begins with the fewest lines and, from 90 Hz on, with half as many pictures, and goes up from there. It began with all the settings
  ask for: the title took 100 to 300 ms for a picture until enough of them were measured. Other settings for the size keep the lines there are.
- The chip's clock doesn't see all: Android and the driver add over 1 ms to each picture. `BESIDES` in pace.c allows for it. Without it
  the phone stayed at 120 Hz with 7.8 ms, and every few pictures one was shown for two turns.
- **Controls on the screen** (`touch.c`, F1 > Touch): a stick, eight buttons, and drawing over the rest of the screen steers through
  mouse.c. They are hidden while there is a pad; one that never says anything (some phones report such) doesn't count once
  somebody touches the screen. Their size, opacity, places, side, the stick's kind and the steering's speed can be set. render.c draws
  them over the finished picture, beside it too. SDL doesn't make mouse events of fingers: the menu takes them itself.
  Its lines are large enough for them, and the same for the mouse, keys and pads.
  Their places come from the size of the picture that Android shows, which isn't always the window's.
- The icon, for Android and Windows, is drawn by `port/tools/icon.py`.
- After the menu, what was held when it closed doesn't reach the game until it is let go, each button for itself (`pad_buttons`).
  It was all or nothing: with a stick held the game got no Start and stayed paused. log.txt names what is held for over 2 seconds,
  and the pads that come and go. All pads are open; the one that was used last counts.
- F1 > Android > Speed test draws the stage's picture with one setting after the other changed; the chip's times are in log.txt.
- A driver is only used by a new process: "Restart to use this driver", or "Restart the game" while one waits, ends the app, and
  `AgainActivity` starts it again.
- performance.txt has the chip's time for each part of a picture. What a phone can't draw 120 times a second with 600 lines it
  draws 60 times, with more lines (`pace.c`).
- When Android takes the activity away without finishing it, the game waits for the next one
  (`port/android/sdl/5-new-activity.patch`) instead of ending. android.txt in the shared log has what Android did with the app.
- `port/src/android/phone.c` with `phone.h`: the disc, the drivers, the shaders' cache. `PHONE` is 1 only there.
- The disc is copied into the app (`DiscFiles.java`): Android gives an address for a file, and a .cue couldn't find its .bin.
- A driver is loaded before the graphics card is looked for, with libadrenotools. The file `gpu_driver_trying` lies there until 120
  pictures were shown: if it is still there at the next start, the phone's own driver is used again.
- Mali and Samsung's Xclipse: a driver copies each function to where it is called, and "Drawn" textures called the whole of VDP2
  some 26 times. The phones' shaders are made without it (`LEAN`, `*_lean_frag`), with the same picture to the dot; Arm's offline
  compiler takes 0.6 s instead of 6 for a Mali-G52. Only what the game needs is made before it starts; the effects, and the shaders
  for "Drawn" when it is chosen, are made while it plays (`later()` in render.c). One that a driver refuses or never finishes is
  left out. `log.txt` has the time of each. Depth clamping, anisotropy and the like, which older Mali lack, are not asked for.
- In the background SDL stops the game; when it is back, the settings are open.
- What a player shares (press long on the icon) is `log.txt`, `performance.txt` and `settings.txt` of the last two runs and what
  Android says about their ends.

## Running
`bulkslash DISC.chd` (or .cue, .bin, .iso), Japanese or with the English patch 1.001: the same program plays both. With a
`.bin` alone there is no CD music: name the `.cue`.
Without a name, it takes an image that lies beside the program, or asks for one, and remembers it; drop another one on the
program to change it.

It is portable: saves, settings and `disc.txt` are in the folder `data` beside the program, and an image beside the program is
found again wherever the folder is moved. `--data FOLDER` puts them elsewhere. Where nothing can be written beside the
program, they are in `%APPDATA%\Bulk Slash` or `~/.local/share/Bulk Slash`; what is there is copied to `data` once.

Every line of the settings menu is an option too, only for that time: `--shape 16:9 --resolution 1440 --glow strong
--rumble light --button-a "Z,Mouse 4,West"`. `--original` and `--modern` set everything; options after them change it further.

Keys at first: arrows or W A S D, Enter (Start), Z X C (A B C), 1 2 3 (X Y Z), Q E (L R); F11: full screen. Pads work too. All can be
changed on the settings' page Buttons: each button of the Saturn's pad takes two keys, mouse buttons (with those at its
sides) or turns of the wheel, and one button, trigger or right stick of a pad. Enter, then press it; Delete empties it.
The page Controls has the rumble (off at first) and the "Control style". In the modern style, which it has at first, the
left stick, the direction buttons and their keys walk and step aside as the robot, and turn the plane; the right stick,
L and R turn the robot, and move the plane sideways. In the original style the game's own layouts say what turns: in its
first one L and R turn the plane, and left and right move it sideways. The modern style is the same with each of the
layouts; it is made of the game's own buttons (`modern_buttons`).

"Swap sticks" makes each stick do what the other did, in flight only (walk with the left one, fly with the right one) or
always; "Invert left Y" and "Invert right Y" turn a stick's up and down around, in flight or always. The game's menus,
the pause and the talks are never swapped or inverted (`play_state`). "Right stick" says what it does in the original
style: nothing, L and R, or what it does on Sega's Twin-Stick, for the English version's controller type D, which the
modern style leaves as it is.

"Mouse steering" (`src/mouse.c`, off at first): moving the mouse turns the robot and points the plane's nose. The port
sets the game's own turning speed, no higher and changing no faster than with its buttons, until the player has turned
as far as the mouse says. Tapping the buttons instead would make the plane lean to and fro. In the modern style the keys
for left and right then move the plane sideways, and those for L and R turn it. If no mouse button does anything yet,
turning it on makes the left one B, the right one C, the middle one A, the two at the side L and R, and the wheel X and
Z; the page Buttons changes them. The pointer is free in the menu and in the pause.

F1 or the pad's Back button opens the settings: a list of pages (Screen, Picture, Effects, Sound, Volume, Controls, Buttons)
for keys, pad or mouse. They are kept in `settings.txt` beside the saves. The page Screen has an FPS counter.

The first start takes longer: the graphics driver makes its programs then, on other threads (`render_init()`), while the
window shows how far it is. `log.txt` beside the saves says how long the last start took, and when the window didn't answer.
"Performance log" (F1, page Screen; `src/perf.c`) writes `performance.txt` there: the machine, the settings, every five seconds how long the
game, sound, pictures and the graphics card take, and frames that came late.
The window can have any size and shape, and comes back as it was left. `--size 1280x720` sets it.
`--help` lists the options with their values; `--no-window --fast --keys 200:s --frames 400 --shot a.bmp` is for tests.

## How it works
- `port/tools/translate.py` makes `port/gen/` (never committed) from `match/`. All variables stay at their Saturn
  addresses, high byte first, in one block of memory (`src/memory.h`); data comes from the player's disc at run time.
- `src/english.c` has what the English patch changed in the code, and is asked when that disc is in. Its texts are read
  where they are on the disc.
- `src/chd.c` reads `.chd` images by itself. `tests/chd.c` compares all sectors with what `chdman` gives.
- `src/input.c` has the keys, the mouse and the pad (`tests/input.c` tries it with a made-up pad), `src/rumble.c` the rumble:
  hits, explosions, the sword, the charged bomb, jumps and changing, stronger when nearer.
- `src/hle.h` lists the library routines that have C of our own. The other routines of Sega's libraries (99 of them)
  are run from the player's disc by a small SH-2, `src/sh2.c`. They are to be replaced one by one. The game's own code
  never runs that way.
- `src/sgl.c` does what SGL did each frame, and on the second CPU: models, sprites, sorting.
- `src/render.c` and `shaders/` draw: VDP1's quads at the chosen resolution, then VDP2's screens in
  one pass, then the effects of a stage, then all of it at the window's size with the player's colors.
  After changing a shader run `python port/tools/compile_shaders.py`.

- `src/sound.c` gives the game's commands to Sega's sound driver, which runs from the player's disc on a 68000
  (`src/m68k.c`) with the sound chip in `src/scsp.c`. The voices (`PCM_`) are played by `sound.c` itself.
  A frame's sound is made on a thread of its own while the frame's pictures are shown (`sound_begin()` in `src/main.c`); the
  game waits for it, so the result is the same as in turn.
  `tests/m68k.py` compares the 68000 with Musashi. `--wav FILE` records what is played.
- `src/movie.c` plays the films with the decoder in `src/cinepak.c`. `tests/film.py` compares it with ffmpeg's.

## Modern features
All are off at first. "Modern preset" in the settings, or `--modern`, turns them on, except what is a matter of taste
(smooth textures, shiny floors, motion blur, sharper, colors, scan lines, echo, deep bass,
night mode); "Original preset", or `--original`, turns them off again.

- **Aspect ratio** (`src/wide.c`): a stage can be 4:3, 16:10, 16:9, 21:9, 32:9, or as the window is, from 9:16 (more to
  see above and below) to 32:9. Menus, films and briefings stay 4:3. The panels stand at the sides, and come to the middle
  while something lies across the places where their picture is cut.
- **Resolution**: the window's, the Saturn's own, or 480 to 4320 lines, whatever the window's size.
- **Smooth motion** (`src/motion.c`): the game makes 30 pictures a second in the stages; the port shows as many as the
  monitor can. Every thing drawn is known again by a note `translate.py` puts before each call that draws, and is shown
  on its way from the last frame to this one. That costs up to one frame (1/30 s) of delay. With a monitor of 60, 120, 180 or
  240 Hz each frame gets the same number of pictures, and the monitor sets the pace; with others each picture shows the
  moment it is seen at. The sky moves by less than one of the Saturn's dots.
  A thing whose age started again is another one with the same number, and isn't moved from there to here; nor is smoke that
  the game puts elsewhere at once. When the system holds a picture up for some milliseconds, the clock doesn't jump with it.
  The game's own bumps (it pushes the player out of what is touched) are as they were.
  The game has several tables for the ground, for some heights each, and changes them at once, so in jumps and flight the ground
  jumped between two frames. With smooth motion the camera says where it is (`ground_from()`), if the table agrees.
- **Wide pictures** (`src/wide.c`): what the game decides by what is on the screen is as on the Saturn; what is drawn goes by
  the picture's real edges, by how large a model is, and also for what is beside the camera (`ball_seen()`). SGL's count of
  what the Saturn can draw leaves these out, or else the player or shots would be missing (`wide_only`).
- **The ground and the sky are on time**: what VDP1 draws is seen a frame later on the Saturn, so the game shows VDP2's
  ground and sky a frame late as well. The port has no such delay, so it shows the ground of the newest frame
  (`read_ground()` in `src/motion.c`: exactly the table the game sends a frame later), or else buildings would slide on it.
- **View distance**: buildings show 2 or 3 times as far away, and the far haze moves back with it.
- **Object distance** (`src/far.c`): what stands around (turrets, tanks, cars, crates, boxes) shows as far away as that too.
  The game makes such a thing only when the player is two squares from it, and what an enemy does begins then. That stays:
  farther away there is only its picture, at the place in the stage's list. Nothing hits it and the radar doesn't show it.
  How it looks comes from the game: it makes the thing in a copy of its memory, which is put back. What flies or drives off
  has no such picture, since it would hang there; it appears where it always did. In stages 6 and 7 the game throws dice for
  the look of cars, crates and barrels, so these can turn or change color when it makes them.
  The picture stays until the game has made its own (a frame later), and if the two stand or lie a little differently, the
  difference goes away little by little (`ease()` in `src/motion.c`), in the picture only.
- **Smooth films**: a film's picture with all of its colors (the Saturn's have 32 steps), each dot shown mixed of the sixteen
  nearest ones. A second decoder goes ahead of the game's for it (`ahead` in `src/movie.c`); the game's memory stays the same.
- **Film motion** (`src/between.c`): the films have 15 pictures a second, and in many places every second one is only the one
  before again. This draws what is between them, by looking for what moved where, on a thread of its own. Where a scene changes
  or a figure would be torn the film's own pictures stay, for a few pictures on. The drawings were 12 or 8 a second and are
  shown for one or two of the film's pictures, so `plan()` in `src/movie.c` spaces them evenly. `tests/between.c` leaves out
  pictures of a film and compares.
- **Field of view**: 50 to 100 degrees across a 4:3 picture, 60 on the Saturn. Only the picture changes: what belongs to the world
  is drawn smaller around the middle (`zoomed_out()` in `src/wide.c`), the panels, texts and portraits stay as they are (`hud`).
- **An even pace** (`src/pace.c`): a thread takes the time the card needs for each picture. When that is longer than one turn of
  the monitor, "Auto resolution" (on at first) draws fewer lines, never fewer than the window has. If that isn't enough each
  picture stays for two turns or more, always as many: for two the monitor keeps the pace (`render_stay()`), for more a clock does,
  because the card would do nothing while a picture is shown again and again.
  A card with little to do runs slower to save power, so what it takes then says little: now and then fewer turns are tried, less
  often each time that fails; and only a card that is late for half a second has too much to do.
  It gets fewer lines then, but fewer pictures only after 4 seconds: with less to do it would get slower still, and stay so. The
  first stage begins with the fewest lines, and more come soon. That size is there from its first picture on (`pace_stage()`). After the menu it starts to measure
  anew. In the same way a few more lines are tried now and then, until the card takes longer in earnest. Then it goes back to
  what it could do, and waits longer each time, up to 4 minutes. For another number of lines one of the 14 pictures needed is made at a time, so that nothing stops. A stage begins with the lines the last one ended with.
- **Loading ahead**: a thread reads all files of the disc after the start (`disc_read_ahead()` in `src/disc.c`), but not films
  and music: 60 MB in a few seconds. To unpack a voice from a `.chd` in the middle of a stage took 10 to 20 ms.
- **Modern pad** on the page Buttons (`input_modern_pad()`): the right trigger fires, the left one jumps, LB and RB turn or slide.
- **Input lag**: `frame_shown()` asks for keys, mouse and pad again after a frame's pictures, right before the game reads its
  pad; what is only tapped in between counts as pressed once, unless the game
  asks only 100 ms later, as after loading (`tapped_until` in `src/input.c`). A key reaches the game after 16 ms on
  average, half of a frame. "Vsync" off (`render_waits()` in `src/render.c`) shows each picture when it is ready: as the
  driver's newest one if it can, or else at once, and that may tear. A clock keeps the pace then.
- **A slow card**: it shows fewer pictures, each with things where they are at that time (`show_moving()`), and leaves out frames
  (`leave_out()`), so the game keeps its speed. Resolution and smooth edges don't multiply beyond what the monitor needs.
- **Smooth edges** (2x2 to 4x4 dots for each one shown), **smooth textures**: soft, or drawn anew
  (`drawn.glsl`: slanted edges of pixel art become lines, by the rule of Hyllian's xBR), **smooth transparency** (instead of every
  second dot).
- **Glow** of explosions, shots, engines and lamps, **light of explosions** on the ground, buildings and machines near them, and
  **ambient occlusion** (darker corners) where things stand or meet: `shaders/glow.frag`, `effects.frag`, `corners.frag`. For these the quads also
  write down each dot's distance and which way it faces, and `vdp2.frag` what shines and what is a panel. Panels never glow, nor does what
  only tells the player something: lock-on marks, the target arrow, arrows and signs over targets, items (`spark_kind()`, `object_kind()` in `motion.c`).
- **Water reflection**: the water mirrors the sky, buildings and machines, with moving ripples, in stage 1 (the sea) and 6 (the ice). The game
  doesn't mark water: `water_at` in `vdp2.frag` knows it by the pieces of the ground's map. The sky is drawn
  once more for it, all around (`whole_sky()`), so it is there wherever the camera looks. Buildings and machines are mirrored only
  while they are on the screen, and fade at its edges.
- **Shiny floors**: the same mirror without ripples, over the floor's own color, in the night city (2), the tunnels (5) and
  the fortress (7).
- **Motion blur** (`blur.frag`): each dot is spread along the way it moved in a part of the game's frame. Your machine and
  the panels stay sharp.
- **Calm distant ground**: up to 25 of the ground's dots are averaged for one far away, so that it flickers less.
- **Sharper**: small differences stand out more, without bright seams (`fit.frag`).
- **Colors**: brightness, contrast, gamma, saturation, the deeper tones of a TV, scan lines.
- **Effects at once** (`src/effects.c`): the game has two channels for sound effects, and one cuts off or keeps out another.
  Each effect is played once on a second copy of the chip and kept; then all that the game asks for are mixed, and follow
  the camera while they sound. The driver goes on with the game's commands, only silently.
- **Speakers** (`src/room.c`): stereo, headphones, 5.1, 7.1, or what the system has. The effects come from where they happen,
  behind the player too; music stays in front, the voices come from the middle. On headphones the farther ear hears an
  effect up to 0.6 ms later and duller. This needs "effects at once: all": the driver itself only knows left and right.
- **Echo** of each stage's place: streets, tunnels, the fortress; none in space, and less above the roofs of the cities.
- **Deep bass** under 90 Hz, by the bass speaker if there is one.
- **Clear sound**: curves instead of lines between samples, and the smoothest voice that fits its 8 bits. It is a small gain:
  1 to 1.6 dB nearer to the original in a test with a made-up voice.
- **Volumes** for music, effects and voices, and a **night mode**. The mix is held under the limit instead of clipping.

## Cheats and starting again
- **Cheats** (`src/cheats.c`), each with its own line: infinite energy, time and weapons, a weapon of your choice for the robot, four
  times stronger shots. After each frame of a stage they set the game's own variables; not in its demos. The presets leave them alone.
- **Restart the game**: the window, settings and saves stay; every part of the port forgets what it knew (`forget_all()` in
  `src/main.c`), and the game's main starts again. In the pilot build `--restart-at N` does it at frame N: all variables, the picture
  and the sound are then the same as after a fresh start.

The game doesn't notice any of the modern features: what it decides by what is on the screen is still worked out for 320 dots.
In the pilot build, `--hash N` prints a sum of the game's variables every N frames: it is the same for all settings.

## State
- [x] Title, menu, stage select, briefing, demos; all seven stages, won with their bosses by the pilot (below)
- [x] Ending, staff roll, the navigators' films, ranking
- [x] Saves: the four places of the game's own menu (CONFIG, BACKUP SELECT) are the files `BUL_SLA__0N.bup` beside the
      settings. Tried: new ones, choosing, coming back after a restart, a full disk, damaged files. The Saturn deleted what
      it couldn't read; here it is kept as `.damaged`
- [x] Sound effects, songs, voices and CD music (measured, not compared with a real Saturn by ear)
- [x] Films: every picture is the same as ffmpeg's, sound and length are right
- [x] The English version: menus, all four controller types, briefings, saves, all seven stages won, staff roll
- [x] `.chd` images: LZMA, deflate, FLAC (all that `chdman` makes at first; not Zstandard)
- [x] Windows, 64 bits. Under Wine all seven stages, pictures, sound, films and saves are the same as on Linux, byte for
      byte. Not tried yet: a real Windows with a real graphics card and pad
- [ ] Steam Deck
- [ ] Android: tried on one device (Adreno 740). To be tried: the controls on the screen, a phone with Mali
- [x] The modern features above, and a settings menu. Not tried yet: a real graphics card's speed, monitors over 60 Hz
- [x] Choosing keys, mouse and pad buttons; rumble. Tried with a made-up pad, not with a real one

## The pilot
A build for tests that plays a stage by itself: it flies to each target and hits what the player's shots could hit.
Its energy and time don't run out, walls don't stop it; the enemies, bosses and the stage's end are the game's.

    python port/tests/pilot_addresses.py
    cmake -S port -B build/pilot -DPILOT=ON
    build/pilot/bulkslash --no-window --fast --keys 200:s,300:s,400:s,500:s,600:s,700:a,... --pilot 4 --frames 6000 DISC

`--halves N --pilot-folder DIR`: from frame N on, each frame and the picture half of the way to it.
`--say-pictures`: when each picture is shown, and how far it is between two frames. `--pilot-hit N`: how hard it hits (24); `--pilot-every N --pilot-folder DIR`: a picture every N frames.
