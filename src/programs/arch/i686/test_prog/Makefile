TARGET_LINKFLAGS += -T $(PROGRAMS32_SRC_DIR)/linker.ld -nostdlib -ffreestanding -O0 -fpic
TARGET_ASMFLAGS=-f elf -g
TARGET_CFLAGS += -ffreestanding -nostdlib -I. -falign-jumps -falign-functions -falign-labels -falign-loops \
	-fstrength-reduce -fomit-frame-pointer -finline-functions -Wno-unused-function -fno-builtin -Werror -Wno-unused-label 	\
	-Wno-cpp -Wno-unused-parameter -nostartfiles -nodefaultlibs -Wall -O0

.PHONY: all clean

all: $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf

$(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf: $(PROGRAMS32_BUILD_DIR)/test_prog/c/test_prog.o $(PROGRAMS32_BUILD_DIR)/test_prog/asm/test_prog.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^
	@echo "--> Linked  " $<

$(PROGRAMS32_BUILD_DIR)/test_prog/c/test_prog.o: ./test_prog.c
	@mkdir -p $(@D)
	@$(TARGET_CC) $(TARGET_CFLAGS) -c -o $@ $^
	@echo "--> Compiled: " $<

$(PROGRAMS32_BUILD_DIR)/test_prog/asm/test_prog.o: ./test_prog.asm
	@mkdir -p $(@D)
	@$(TARGET_ASM) $(TARGET_ASMFLAGS) -o $@ $^
	@echo "--> Assembled: " $<

clean:
	@rm -rf $(PROGRAMS32_BUILD_DIR)/test_prog