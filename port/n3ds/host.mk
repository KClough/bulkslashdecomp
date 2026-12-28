# make -C port -f n3ds/host.mk [SCSP=scsp] [RENDER=render_null] [B=folder]: the 3DS's core as a program for this computer
SCSP ?= scsp_n3ds
RENDER ?= render_null
B ?= ../build/n3ds-host-$(SCSP)
F = -O2 -g -MMD -DBULKSLASH_N3DS -DPILOT -fsigned-char -ffp-contract=off -fwrapv -fno-strict-aliasing -In3ds/compat -Isrc -In3ds/src $(X)
SRC = $(wildcard gen/*.c) n3ds/gen/dsp.c $(patsubst %,src/%.c,base sgl sgl_math sh2 gfs english backup cheats wide cinepak $(if $(filter scsp,$(SCSP)),m68k)) tests/pilot.c \
  $(patsubst %,n3ds/src/%.c,main_n3ds motion_n3ds movie_n3ds sound_n3ds disc_n3ds stubs_n3ds vdp_n3ds plat_host $(RENDER)) \
  $(if $(filter scsp,$(SCSP)),src/scsp.c,n3ds/src/$(SCSP).c)
O = $(patsubst %.c,$(B)/%.o,$(SRC))
$(B)/bulkslash: $(O)
	cc $(X) $^ -o $@ -lm
$(B)/gen/%.o: gen/%.c
	@mkdir -p $(@D); cc $(F) -w -c $< -o $@
$(B)/%.o: %.c
	@mkdir -p $(@D); cc $(F) -Wall -Wextra -c $< -o $@
-include $(O:.o=.d)
