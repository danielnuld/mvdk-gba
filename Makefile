# The ROM, rebuilt and compared byte for byte with the user's (md5 below).
MD5 := ceda12928a686878795def3b413ccfc2
.DELETE_ON_ERROR:
AS := arm-none-eabi-as -mcpu=arm7tdmi -mthumb-interwork
LD := arm-none-eabi-ld

compare: build/mvdk.gba
	@if echo "$(MD5)  $<" | md5sum -c --status; then echo "mvdk.gba: OK"; else \
	  cmp $< baserom.gba | awk '{ printf "mvdk.gba: differs at 0x%08X\n", 0x08000000 + $$5 - 1 }'; exit 1; fi

build/mvdk.gba: build/mvdk.elf
	arm-none-eabi-objcopy -O binary $< $@

build/mvdk.elf: build/rom.o ld_script.ld
	$(LD) -T ld_script.ld $< -o $@

build/rom.o: build/rom.s
	$(AS) $< -o $@

# the ROM as assembly (Nintendo's code: generated here, never committed); raw.txt: instructions kept as bytes;
# the functions decompiled in src/ go in as agbcc compiles them
C_ASM := $(patsubst src/%.c,build/src/%.s,$(filter-out src/nonmatching/%,$(wildcard src/*.c src/*/*.c)))
build/rom.s: baserom.ok symbols.txt tools/split.py tools/disasm.py $(wildcard raw.txt) $(C_ASM)
	@mkdir -p build
	python3 tools/split.py baserom.gba symbols.txt $@ $(C_ASM)

# the game's compiler and flags (tools/check.py: the same)
AGBCC ?= /root/agbcc/agbcc
CFLAGS := -mthumb-interwork -O2 -fhex-asm
# the AGB SDK flash library was built at -O1
build/src/flash/%.s: src/flash/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	cpp -nostdinc -undef -Iinclude $< | $(AGBCC) $(subst -O2,-O1,$(CFLAGS)) -o $@
build/src/%.s: src/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	cpp -nostdinc -undef -Iinclude $< | $(AGBCC) $(CFLAGS) -o $@

# a playable ROM with the non-matching drafts too (not byte-identical): each draft's original starts with a jump to
# the draft's code, which goes after the ROM's content (tools/split.py --nm)
NM_ASM := $(patsubst src/nonmatching/%.c,build/nm/%.s,$(wildcard src/nonmatching/sub_*.c))
build/nm/%.s: src/nonmatching/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	cpp -nostdinc -undef -Iinclude $< | $(AGBCC) $(CFLAGS) -o $@
build/rom_nm.s: baserom.ok symbols.txt tools/split.py tools/disasm.py $(wildcard raw.txt) $(C_ASM) $(NM_ASM)
	python3 tools/split.py baserom.gba symbols.txt $@ $(C_ASM) --nm $(NM_ASM)
build/mvdk_nm.gba: build/rom_nm.s ld_script.ld
	$(AS) $< -o build/rom_nm.o
	$(LD) -T ld_script.ld build/rom_nm.o -o build/mvdk_nm.elf
	arm-none-eabi-objcopy -O binary build/mvdk_nm.elf $@
nonmatching: build/mvdk_nm.gba

# after a mismatch: the differing instructions go to raw.txt (then make again)
raw: build/mvdk.gba
	python3 tools/split.py --find-raw build/mvdk.gba || true

# the user's ROM, checked before anything is built from it
baserom.ok: baserom.gba
	@echo "$(MD5)  baserom.gba" | md5sum -c --status || { echo "baserom.gba: not the expected ROM (md5 $(MD5))"; exit 1; }
	@touch $@

# Ghidra's C drafts of every function into build/drafts/ (tools/draft.sh; minutes)
drafts:
	sh tools/draft.sh

clean:
	rm -rf build baserom.ok
.PHONY: compare clean drafts raw nonmatching
