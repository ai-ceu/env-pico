# make SRC=exs/birds/birds-00.ceu        compiles to build/birds-00
# make SRC=exs/birds/birds-00.ceu run    and runs it
#
# PICO_DIR is the C library (pico-sdl), in `c/`, as in https://github.com/ia-atmos/env-pico

LANG_DIR ?= ../lang
PICO_DIR ?= c
SRC      ?= exs/birds/birds-00.ceu

OUT = build/$(basename $(notdir $(SRC)))

all: $(OUT)

$(OUT): $(SRC) env.ceu env.h $(LANG_DIR)/ceu $(LANG_DIR)/src/ceu.h
	@mkdir -p build
	$(LANG_DIR)/ceu env.ceu $(SRC) > $(OUT).c
	$(MAKE) -C $(PICO_DIR) lib
	$(CC) -O2 -I$(LANG_DIR)/src -I. -I$(PICO_DIR)/src $(OUT).c -o $@ \
	    -L$(PICO_DIR)/src -lpico-sdl -lSDL2 -lSDL2_ttf -lSDL2_image -lSDL2_mixer -lSDL2_gfx -lm

$(LANG_DIR)/ceu: $(LANG_DIR)/src/ceu.c
	$(MAKE) -C $(LANG_DIR)

# the images are relative to the program
run: $(OUT)
	cd $(dir $(SRC)) && $(abspath $(OUT))

clean:
	rm -rf build

.PHONY: all run clean
