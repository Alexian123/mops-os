TEST_PROG_SRC_DIR=$(PROGRAMS32_SRC_DIR)/test_prog

.PHONY: all clean test_prog

all: blank

blank:
	$(MAKE) -C $(TEST_PROG_SRC_DIR)

clean:
	$(MAKE) -C $(TEST_PROG_SRC_DIR) clean
	@rm -rf $(PROGRAMS32_BUILD_DIR)