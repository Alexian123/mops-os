TARGET_CFLAGS += -I.

.PHONY: all clean

all: $(PROGRAMS32_BUILD_DIR)/bobinit/bobinit.elf

$(PROGRAMS32_BUILD_DIR)/bobinit/bobinit.elf: $(PROGRAMS32_BUILD_DIR)/bobinit/bobinit.o
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) -o $@ $^ $(LIB32_ELF)
	@echo "--> Linked  bobinit.elf"

$(PROGRAMS32_BUILD_DIR)/bobinit/bobinit.o: ./bobinit.c
	@mkdir -p $(@D)
	@$(TARGET_CC) $(TARGET_CFLAGS) -c -o $@ $^
	@echo "--> Compiled: " $<

clean:
	@rm -rf $(PROGRAMS32_BUILD_DIR)/bobinit