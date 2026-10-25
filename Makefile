# The ROM, rebuilt and compared byte for byte with the user's (md5 below).
MD5 := ceda12928a686878795def3b413ccfc2
AS := arm-none-eabi-as -mcpu=arm7tdmi -mthumb-interwork
LD := arm-none-eabi-ld

build/mvdk.gba: build/mvdk.elf
	arm-none-eabi-objcopy -O binary $< $@
	@if echo "$(MD5)  $@" | md5sum -c --status; then echo "mvdk.gba: OK"; else \
	  cmp $@ baserom.gba | awk '{ printf "mvdk.gba: differs at 0x%08X\n", 0x08000000 + $$5 - 1 }'; exit 1; fi

build/mvdk.elf: build/rom.o ld_script.ld
	$(LD) -T ld_script.ld $< -o $@

build/rom.o: rom.s baserom.ok
	@mkdir -p build
	$(AS) $< -o $@

# the user's ROM, checked before anything is built from it
baserom.ok: baserom.gba
	@echo "$(MD5)  baserom.gba" | md5sum -c --status || { echo "baserom.gba: not the expected ROM (md5 $(MD5))"; exit 1; }
	@touch $@

clean:
	rm -rf build baserom.ok
.PHONY: clean
