TARGET_LINKFLAGS += -T $(PROGRAMS32_SRC_DIR)/linker.ld -nostdlib -ffreestanding -O0 -fpic
TARGET_ASMFLAGS=-f elf -g

.PHONY: all clean

all: $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf

$(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf: $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^
	@echo "--> Linked  " $<

$(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.o: test_prog.asm
	@mkdir -p $(@D)
	@$(TARGET_ASM) $(TARGET_ASMFLAGS) -o $@ $^
	@echo "--> Assembled: " $<

clean:
	@rm -rf $(PROGRAMS32_BUILD_DIR)/test_prog