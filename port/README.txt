BULK SLASH - Windows, Linux, Steam Deck and Android, 64 bits

Bring your own copy of the game: no game files are included. The image of your
disc can be .chd, .cue, .iso or .bin; Japanese, or with the English patch 1.001.

WINDOWS
Unpack the zip and start bulkslash.exe. It uses the image that lies beside it,
or asks for one, and remembers it. To change it, drop another image on
bulkslash.exe. Nothing has to be installed; it needs Windows 10 or 11 and a
graphics driver with Vulkan (the usual ones of AMD, NVIDIA and Intel have it).

LINUX
Unpack the .tar.gz and start bulkslash. It needs glibc 2.31 or newer (Ubuntu
20.04, Debian 11, Fedora 32 or later) and a Vulkan driver. If no window for
choosing a file opens, put the image beside bulkslash.

STEAM DECK
1. In Desktop Mode, unpack the .tar.gz and put the image of your disc in the
   same folder.
2. In Steam: Games, "Add a Non-Steam Game to My Library", Browse, bulkslash.
3. Start it from Desktop or Game Mode. No Proton is needed.
The View button opens the settings.

ANDROID
Android 11 or newer, 64 bits, with Vulkan 1.1. Without a controller there are
buttons on the screen; the page Touch in the settings changes them.
1. Install the .apk and start it. It asks for the image of your disc and copies
   it into the app: best a .chd (one file). Of a .cue, choose it and all of its
   .bin files together (press long on the first).
2. Select, or Android's Back, opens the settings.
Page Android there: another disc, and other graphics drivers for Adreno
(Turnip), a .zip as they come; Mali and Samsung's Xclipse can't change theirs.
A driver is used from the next start on. If the game doesn't come up with it,
start it again: the phone's own is back.
Something wrong? Press long on the app's icon, "Share log".
Removing the app removes its saves too.

F1 (or the pad's Back button)  settings, for keys, pad or mouse
F11                            full screen
Arrows or W A S D, Enter = Start, Z X C = A B C, 1 2 3 = X Y Z, Q E = L R

At first all is as on the Saturn. F1, "Modern preset" turns on the
modern picture and sound. Rumble, the sticks and steering with the mouse are
on the page Controls; keys, mouse buttons and the pad on the page Buttons.
"Modern pad" there: the triggers fire and jump, LB and RB turn or slide.
Cheats have a page too. "Restart the game" goes back to the start; "Quit" leaves
it.

The first start takes longer: the graphics are prepared, and a bar shows how
far it is. If something is slow, data/log.txt says what took how long.
F1, Screen, "Field of view": higher shows more around you (60 is the game's).
"Auto resolution" lowers a resolution your card is too slow for, by itself.
"Vsync" Off: less input lag, but the picture may tear.

For slow or uneven play: F1, Screen, "Performance log" On, play the slow part
for a minute or two; data/performance.txt then says where the time goes.

Portable: saves and settings are in the folder "data" beside the program.
Every setting is an option too, for that time only, such as
  bulkslash --modern --shape 21:9 --resolution 1440 --rumble light
"bulkslash --help" in a command window lists them all.

CREDITS
Bulk Slash port by wootbeer, https://github.com/wootbeer
Made with SDL 3 and, on Android, libadrenotools by Billy Laws.
