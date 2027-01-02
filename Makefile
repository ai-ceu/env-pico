# make SRC=exs/birds/birds-00.ceu        compiles to build/birds-00
# make SRC=exs/birds/birds-00.ceu run    and runs it
#
# `ceu` calls the C compiler, as in `env.cfg`.

LANG_DIR ?= ../lang
SRC      ?= exs/birds/birds-00.ceu

OUT = build/$(basename $(notdir $(SRC)))

all: $(OUT)

$(OUT): $(SRC) env.ceu env.h env.cfg $(LANG_DIR)/ceu $(LANG_DIR)/src/ceu.h
	$(LANG_DIR)/ceu --env=. $(SRC)

$(LANG_DIR)/ceu: $(LANG_DIR)/src/ceu.c
	$(MAKE) -C $(LANG_DIR)

# the images are relative to the program
run: $(OUT)
	cd $(dir $(SRC)) && $(abspath $(OUT))

clean:
	rm -rf build

.PHONY: all run clean
