TARGET_LINKFLAGS += -T $(PROGRAMS32_SRC_DIR)/linker.ld -nostdlib -ffreestanding -O0 -fpic 
TARGET_CFLAGS += -ffreestanding -nostdlib -nostdinc -falign-jumps -falign-functions -falign-labels -falign-loops \
	-fstrength-reduce -fomit-frame-pointer -finline-functions -Wno-unused-function -fno-builtin -Werror -Wno-unused-label 	\
	-Wno-cpp -Wno-unused-parameter -nostartfiles -nodefaultlibs -Wall -O0 -I$(LIBC32_INCLUDE_DIR)

export LIB32_ELF=$(LIBC32_BUILD_DIR)/libc32.elf

TEST_PROG_SRC_DIR=$(PROGRAMS32_SRC_DIR)/test_prog
BOBINIT_SRC_DIR=$(PROGRAMS32_SRC_DIR)/bobinit
MOJOSH_SRC_DIR=$(PROGRAMS32_SRC_DIR)/mojosh

.PHONY: all clean bobinit test_prog mojosh

all: bobinit test_prog mojosh

bobinit:
	$(MAKE) -C $(BOBINIT_SRC_DIR)

test_prog:
	$(MAKE) -C $(TEST_PROG_SRC_DIR)

mojosh:
	$(MAKE) -C $(MOJOSH_SRC_DIR)

clean:
	$(MAKE) -C $(BOBINIT_SRC_DIR) clean
	$(MAKE) -C $(TEST_PROG_SRC_DIR) clean
	$(MAKE) -C $(MOJOSH_SRC_DIR) clean
	@rm -rf $(PROGRAMS32_BUILD_DIR)