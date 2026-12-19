TARGET_CFLAGS += -I.

.PHONY: all clean

all: $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf

$(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf: $(PROGRAMS32_BUILD_DIR)/test_prog/c/test_prog.o $(PROGRAMS32_BUILD_DIR)/test_prog/asm/test_prog.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^ $(LIB32_ELF)
	@echo "--> Linked  test_prog.elf"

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