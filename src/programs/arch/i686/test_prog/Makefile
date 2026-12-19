TARGET_CFLAGS += -I.

.PHONY: all clean

all: $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf

$(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf: $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^ $(LIB32_ELF)
	@echo "--> Linked  test_prog.elf"

$(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.o: ./test_prog.c
	@mkdir -p $(@D)
	@$(TARGET_CC) $(TARGET_CFLAGS) -c -o $@ $^
	@echo "--> Compiled: " $<

clean:
	@rm -rf $(PROGRAMS32_BUILD_DIR)/test_prog