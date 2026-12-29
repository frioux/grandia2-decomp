# Matching decompilation of Grandia II (USA, SLUS_201.94).
# Run inside the build container: tools/docker.sh make <target>, or from
# another machine tools/remote.sh make <target>.
#
#   make setup DISC=dir   copy the code files from an extracted disc
#   make check            split, build and compare all seven files

DISC ?=

BINARIES := main field battle title movie ending copylogo

CROSS   := mips-linux-gnu-
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy

ASFLAGS := -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -I asm/include -I include
LDFLAGS := -EL --no-check-sections

BUILD := build
SPLIT := $(BUILD)/.split

all: check

setup:
	python3 tools/setup.py "$(DISC)"
	tools/get_compilers.sh

# --- disassembly -------------------------------------------------------------

split: $(SPLIT)
$(SPLIT): $(BINARIES:%=config/%.yaml) $(wildcard src/*/*.c) $(wildcard config/symbol_addrs*.txt) tools/modules.py
	$(RM) -r asm assets linker_scripts $(BUILD)/asm $(BUILD)/assets $(BUILD)/src
	@mkdir -p $(BUILD)
	@# one splat per file, side by side. All they share is asm/include, whose
	@# files each writes whole with the same contents, and nothing reads them yet.
	@jobs=; for b in $(BINARIES); do \
		echo "splat $$b"; \
		python3 -m splat split config/$$b.yaml >$(BUILD)/split.$$b.log 2>&1 & \
		jobs="$$jobs $$b:$$!"; \
	done; \
	failed=0; for j in $$jobs; do \
		wait $${j#*:} || { echo "splat $${j%:*} failed:"; tail -20 $(BUILD)/split.$${j%:*}.log; failed=1; }; \
	done; exit $$failed
	@# splat labels a function that a table points to as a jump table target,
	@# which leaves it without a symbol type
	@sed -i 's/^jlabel func_/glabel func_/' asm/*/*.s
	@python3 tools/modules.py split
	@touch $@

# --- build -------------------------------------------------------------------
# The list of objects comes from the linker scripts splat writes, so building
# is a second make run after the split.

check: split
	@$(MAKE) --no-print-directory verify

-include $(BINARIES:%=linker_scripts/%.d)

# Code is only 8-aligned (functions), where the assembler would say 16; so are
# the pieces .rodata is cut into around the C files that own some of it. A piece
# can start 4 past such a boundary (after hand-written library code; its name,
# the address, ends in 4 or C): it is 4-aligned, and the ".align 3" lines splat
# puts in front of functions would pad it wrongly.
UNALIGNED = $(filter %4 %C,$*)
$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(if $(UNALIGNED),sed '/^\.align 3$$/d' $< | $(AS) $(ASFLAGS) -o $@ -,$(AS) $(ASFLAGS) -o $@ $<)
	$(if $(findstring /data/,$@),,$(OBJCOPY) --set-section-alignment .text=$(if $(UNALIGNED),4,8) $@)
	$(if $(findstring .rodata.o,$@),$(OBJCOPY) --set-section-alignment .rodata=8 $@)

# the compiler is tools/fast/g2cc.c; tools/compile.py builds it the same way,
# one per C library, as the build machine shares this tree with the container
G2CC := $(BUILD)/tools/$(shell getconf GNU_LIBC_VERSION | tr ' ' -)/g2cc
$(G2CC): tools/fast/g2cc.c tools/fast/g2fix.h
	@mkdir -p $(dir $@)
	gcc -O2 -Wall -o $@ $<

C_HEADERS := $(wildcard include/*.h)
$(BUILD)/src/%.o: src/%.c $(G2CC) $(C_HEADERS)
	@mkdir -p $(dir $@)
	$(G2CC) $< $@

$(BUILD)/assets/%.o: assets/%.bin
	@mkdir -p $(dir $@)
	$(OBJCOPY) -I binary -O elf32-tradlittlemips -B mips:5900 $< $@
$(BUILD)/assets/tail.o: assets/tail.bin
	@mkdir -p $(dir $@)
	$(OBJCOPY) -I binary -O elf32-tradlittlemips -B mips:5900 \
		--rename-section .data=.rodata,alloc,load,readonly,data,contents $< $@

# C may name data and functions by address (D_XXXXXXXX, func_XXXXXXXX) that no
# object defines: tools/c_syms.py provides those.
$(BUILD)/%.elf: linker_scripts/%.ld tools/c_syms.py
	python3 tools/c_syms.py $(BUILD)/$*.syms.ld $(BUILD)/src/$* $(BUILD)/asm/$*
	$(LD) $(LDFLAGS) -Map $(@:.elf=.map) -o $@ -T $< -T $(BUILD)/$*.syms.ld \
		-T linker_scripts/$*.undefined_syms.txt -T linker_scripts/$*.undefined_funcs.txt \
		|| { python3 tools/check.py --pieces $*; exit 1; }

# the flat images: main is the ELF's loadable segment
$(BUILD)/main.rom: $(BUILD)/main.elf
	$(OBJCOPY) -O binary -j .main -j .small $< $@

$(BUILD)/%.rom: $(BUILD)/%.elf
	$(OBJCOPY) -O binary -j .$* $< $@

# the battle modules: only the functions written in C are compiled; each is
# set against every module that has a copy (tools/modules.py)
MODULE_OBJS := $(patsubst src/%.c,$(BUILD)/src/%.o,$(wildcard src/modules/*.c))

verify: $(BINARIES:%=$(BUILD)/%.rom) $(MODULE_OBJS)
	@python3 tools/check.py
	@python3 tools/modules.py check

# --- reports -----------------------------------------------------------------

progress: check
	@python3 tools/progress/report.py

# on a machine that can push to origin, outside the container
progress-publish:
	tools/progress/publish.sh

clean:
	$(RM) -r asm assets linker_scripts $(BUILD)

.PHONY: all setup split check verify progress progress-publish clean

# --- fast loop ---------------------------------------------------------------
# Compile-and-score tools that run on the build machine outside the container
# (AGENTS.md, "Fast loop"). They build their engine themselves; this is the
# same build as one command.

fast: $(BUILD)/fast/g2score
$(BUILD)/fast/g2score: tools/fast/g2score.c tools/fast/g2fix.h
	@mkdir -p $(dir $@)
	gcc -O2 -Wall -pthread -o $@ $<

# hold the engine to the build's compiler (tools/remote.sh --host make fast-test)
fast-test:
	python3 -B tools/fast/selftest.py

.PHONY: fast fast-test

# --- disc image ---------------------------------------------------------------
# Runs outside the container (it only needs python3 and the original image):
# tools/remote.sh --host make iso. BUILDDIR is the code files to put in,
# FILES a tree of further files to replace or add.

ISO ?= $(HOME)/Grandia II (USA).iso
BUILDDIR ?= $(BUILD)
ISO_OUT ?= iso/grandia2.iso
FILES ?=

iso:
	python3 tools/iso_build.py "$(ISO)" $(ISO_OUT) --build $(BUILDDIR) $(if $(FILES),--files $(FILES)) $(ISOFLAGS)

.PHONY: iso

# Boot test of builds with code moved to new addresses (tools/shift_test.py).
# Runs outside the container, after check: tools/remote.sh --host make shift-test

shift-test:
	tools/shift_boot.sh --code-from 0 title copylogo
	tools/shift_boot.sh --code-from 0x191000 field

.PHONY: shift-test

# --- mods ---------------------------------------------------------------------
# Modified builds, off by default: src/mod/ is compiled only here, with
# -DMOD_..., and added on top of the matching files (tools/mod_build.py).
#   make mod MOD=MOD_VOICE_HOOK
# then, outside the container: make iso BUILDDIR=build/mod

MOD ?=

mod: check
	python3 tools/mod_build.py $(MOD)

.PHONY: mod

# The voice mod (docs/voice-mod.md), outside the container:
# tools/remote.sh --host make voice-test
voice-test:
	python3 -B tools/mod_voice_test.py

# the harder cases (tools/mod_voice_scenes.py; SCENES="npc auto" for some)
voice-scenes:
	python3 -B tools/mod_voice_scenes.py $(SCENES)

# VOICE.PAK from the generated clips (PACKFLAGS: tools/voice/pack_build.py
# --help), and a disc image that plays it
VOICE_OUT ?= $(HOME)/grandia2/voice/pack
PACKFLAGS ?=

voice-pack:
	python3 -B tools/voice/pack_build.py --out "$(VOICE_OUT)" $(PACKFLAGS)

voice-iso: voice-pack
	tools/docker.sh make -j16 mod MOD=MOD_VOICE
	$(MAKE) iso BUILDDIR=build/mod ISO_OUT=iso/grandia2-voice.iso ISOFLAGS="VOICE.PAK=$(VOICE_OUT)/VOICE.PAK"

# the generated clips in the game, transcribed (tools/mod_voice_rehearsal.py)
MAPS ?=
voice-rehearsal:
	python3 -B tools/mod_voice_rehearsal.py $(MAPS)

.PHONY: voice-rehearsal voice-test voice-scenes voice-pack voice-iso

# outside the container: tools/remote.sh --host make mod-test
mod-test:
	tools/mod_test.sh MOD_VOICE_HOOK

.PHONY: mod-test
