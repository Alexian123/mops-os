TEST_PROG_SRC_DIR=$(PROGRAMS32_SRC_DIR)/test_prog

.PHONY: all clean test_prog

all: test_prog

test_prog:
	$(MAKE) -C $(TEST_PROG_SRC_DIR)

clean:
	$(MAKE) -C $(TEST_PROG_SRC_DIR) clean
	@rm -rf $(PROGRAMS32_BUILD_DIR)