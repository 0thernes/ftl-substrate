CC ?= gcc
GIT_SHA := $(shell git rev-parse --verify HEAD 2>/dev/null || echo unknown)
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -ffp-contract=off -fno-strict-aliasing -Iinclude
CFLAGS += -DFSA_GIT_SHA=\"$(GIT_SHA)\"
LDFLAGS ?= -lm -lpthread

SRC := src/sha256.c src/philox.c src/posit16.c src/num.c src/dot.c src/dot_avx2.c \
	src/vm.c src/asm.c src/compile.c src/geom.c src/cog.c src/hal.c src/world.c \
	src/demo.c src/gpu.c src/schema.c src/atlas.c src/exec.c src/hume.c \
	src/feral_shake.c src/feral_extract.c src/feral.c src/verbs.c src/verbs_body.c \
	src/soup.c src/serve.c src/visual.c src/styles.c src/glyph.c \
	src/softbody.c src/assay.c src/hume_next.c src/harvest.c src/atlas_gap.c src/lineage.c \
	src/climb.c src/hume_rnn.c src/checks.c src/oevo.c
OBJ := $(patsubst src/%.c,build/%.o,$(SRC))

.PHONY: all test bench hw demos cube clean

all: build/ftl build/test_ftl

build:
	mkdir -p build

build/%.o: src/%.c include/fsa.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/ftl: $(OBJ) src/main.c | build
	$(CC) $(CFLAGS) -o $@ src/main.c $(OBJ) $(LDFLAGS)

build/test_ftl: $(OBJ) tests/test_all.c | build
	$(CC) $(CFLAGS) -o $@ tests/test_all.c $(OBJ) $(LDFLAGS)

build/test_verbs: $(OBJ) tests/test_verbs.c | build
	$(CC) $(CFLAGS) -o $@ tests/test_verbs.c $(OBJ) $(LDFLAGS)

test: build/test_ftl build/test_verbs build/ftl
	./build/test_ftl
	./build/test_verbs
	./build/ftl demo life
	./build/ftl demo nn
	./build/ftl demo alife
	./build/ftl demo jepa
	./build/ftl demo geom
	./build/ftl demo lev examples/levenshtein.ftl0
	./build/ftl demo atlas
	./build/ftl demo hume
	./build/ftl demo soup
	./build/ftl demo gaps
	python3 tools/emit_checks.py spec/checks_825.json ./build/ftl docs/CHECKS.md

bench: build/ftl
	./build/ftl bench

hw: build
	iverilog -g2005 -o build/tb_trit hw/trit9_alu.v hw/tb_trit9.v && vvp build/tb_trit
	iverilog -g2005 -o build/tb_cpu hw/trit9_alu.v hw/cpu_pipe.v hw/tb_cpu.v && vvp build/tb_cpu
	yosys -q -p "read_verilog hw/trit9_alu.v; synth_ice40 -top trit9_add -json build/trit.json"
	nextpnr-ice40 --hx1k --package tq144 --json build/trit.json --asc build/trit.asc --freq 12 > build/nextpnr.log
	@echo "---- nextpnr timing (tail) ----"
	@tail -n 30 build/nextpnr.log

demos: test

cube: docs/CUBE.md

docs/CUBE.md: spec/alife_cube_v3.csv tools/gen_cube.py
	python3 tools/gen_cube.py spec/alife_cube_v3.csv docs/CUBE.md

clean:
	rm -rf build
