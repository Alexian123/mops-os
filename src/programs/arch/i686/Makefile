export PROGRAMS32_BUILD_DIR=$(BUILD_DIR)/programs32

BLANK_SRC_DIR=$(PROGRAMS32_SRC_DIR)/blank

.PHONY: all clean blank

all: blank

blank:
	$(MAKE) -C $(BLANK_SRC_DIR)

clean:
	$(MAKE) -C $(BLANK_SRC_DIR) clean
	@rm -rf $(PROGRAMS32_BUILD_DIR)