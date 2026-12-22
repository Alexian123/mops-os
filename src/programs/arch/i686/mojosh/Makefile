TARGET_CFLAGS += -I.

.PHONY: all clean mojosh

all: mojosh

mojosh: $(PROGRAMS32_BUILD_DIR)/mojosh/mojosh.elf

$(PROGRAMS32_BUILD_DIR)/mojosh/mojosh.elf: $(PROGRAMS32_BUILD_DIR)/mojosh/mojosh.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^ $(LIB32_ELF)
	@echo "--> Linked  test_prog.elf"

$(PROGRAMS32_BUILD_DIR)/mojosh/mojosh.o: ./mojosh.c
	@mkdir -p $(@D)
	@$(TARGET_CC) $(TARGET_CFLAGS) -c -o $@ $^
	@echo "--> Compiled: " $<

clean:
	@rm -rf $(PROGRAMS32_BUILD_DIR)/mojosh