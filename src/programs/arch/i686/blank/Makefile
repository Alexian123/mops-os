TARGET_LINKFLAGS += -T $(PROGRAMS32_SRC_DIR)/linker.ld -nostdlib -ffreestanding -O0 -fpic
TARGET_ASMFLAGS=-f elf -g

.PHONY: all clean

all: $(PROGRAMS32_BUILD_DIR)/blank/blank.bin

$(PROGRAMS32_BUILD_DIR)/blank/blank.bin: $(PROGRAMS32_BUILD_DIR)/blank/blank.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^
	@echo "--> Linked  " $<

$(PROGRAMS32_BUILD_DIR)/blank/blank.o: blank.asm
	@mkdir -p $(@D)
	@$(TARGET_ASM) $(TARGET_ASMFLAGS) -o $@ $^
	@echo "--> Assembled: " $<

clean:
	@rm -rf $(PROGRAMS32_BUILD_DIR)/blank