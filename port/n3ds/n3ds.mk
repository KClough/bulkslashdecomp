# make -C port -f n3ds/n3ds.mk [MODE=play|test|check] [SCSP=scsp] [RENDER=render_null]: build/n3ds-MODE/bulkslash.3dsx
# test: with the pilot and the hashes. check: test, and accesses through NULL or at uneven addresses end it (Azahar allows both, the console doesn't)
, := ,
MODE ?= play
SCSP ?= scsp_n3ds
RENDER ?= render_n3ds
B ?= ../build/n3ds-$(MODE)
CC = arm-none-eabi-gcc
VERSION := $(word 3,$(shell grep '^project' CMakeLists.txt))
ARCH = -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
F = $(ARCH) -g -MMD -mword-relocations -ffunction-sections -fdata-sections -D__3DS__ -DBULKSLASH_N3DS -DBULKSLASH_VERSION='"$(VERSION)"' -fsigned-char -ffp-contract=off \
  -fwrapv -fno-strict-aliasing -In3ds/compat -Isrc -In3ds/src -I$(B) -I$(DEVKITPRO)/libctru/include $(X) \
  $(if $(filter play,$(MODE)),,-DPILOT) $(if $(filter check,$(MODE)),-fsanitize=null$(,)alignment -fsanitize-undefined-trap-on-error)
SRC = $(wildcard gen/*.c) n3ds/gen/dsp.c $(patsubst %,src/%.c,base sgl sgl_math sh2 gfs english backup cheats wide cinepak menu $(if $(filter scsp,$(SCSP)),m68k)) \
  $(if $(filter play,$(MODE)),,tests/pilot.c) \
  $(patsubst %,n3ds/src/%.c,main_n3ds motion_n3ds movie_n3ds sound_n3ds disc_n3ds stubs_n3ds vdp_n3ds pad_3ds menu_n3ds state_n3ds plat_3ds $(RENDER)) \
  $(if $(filter scsp,$(SCSP)),src/scsp.c,n3ds/src/$(SCSP).c)
SHADERS = $(if $(filter render_null,$(RENDER)),,$(patsubst n3ds/src/%.v.pica,$(B)/%_shbin.o,$(wildcard n3ds/src/*.v.pica)))
O = $(patsubst %.c,$(B)/%.o,$(SRC))
$(B)/bulkslash.3dsx: $(B)/bulkslash.elf
	@smdhtool --create "Bulk Slash" "Bulk Slash for the New 3DS" "wootbeer, KClough" $(or $(ICON),n3ds/cia/icon.png) $(B)/bulkslash.smdh > /dev/null
	3dsxtool $< $@ --smdh=$(B)/bulkslash.smdh
$(B)/bulkslash.elf: $(O) $(SHADERS)
	@$(CC) -specs=3dsx.specs $(ARCH) -Wl,--gc-sections,-Map,$(B)/bulkslash.map $^ -L$(DEVKITPRO)/libctru/lib -lcitro3d -lctru -lm -o $@
$(B)/%_shbin.o: n3ds/src/%.v.pica
	@mkdir -p $(B); picasso -o $(B)/$*.shbin $<; cd $(B) && cp $*.shbin $*_shbin && bin2s -H $*_shbin.h $*_shbin > $*_shbin.s && $(CC) -x assembler-with-cpp -c $*_shbin.s -o $*_shbin.o
$(O): $(SHADERS)
$(B)/gen/%.o: gen/%.c
	@mkdir -p $(@D); $(CC) $(F) -O2 -w -c $< -o $@
$(B)/n3ds/src/render_n3ds.o $(B)/n3ds/src/vdp_n3ds.o: F += -O3 -ffast-math
$(B)/%.o: %.c
	@mkdir -p $(@D); $(CC) -O2 $(F) -Wall -Wextra -c $< -o $@
-include $(O:.o=.d)
