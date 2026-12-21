TARGET_LD=i686-elf-ld
TARGET_LINKFLAGS= -m elf_i386 -relocatable
TARGET_CFLAGS += -ffreestanding -nostdlib -nostdinc -I. -falign-jumps -falign-functions -falign-labels -falign-loops \
	-fstrength-reduce -fomit-frame-pointer -finline-functions -Wno-unused-function -fno-builtin -Werror -Wno-unused-label 	\
	-Wno-cpp -Wno-unused-parameter -nostartfiles -nodefaultlibs -Wall -O0 -I$(LIBC32_INCLUDE_DIR)

HEADERS_C=$(shell find . -type f -name "*.h")
SOURCES_C=$(shell find . -type f -name "*.c")
OBJECTS_C=$(patsubst %.c, $(LIBC32_BUILD_DIR)/c/%.o, $(SOURCES_C))

HEADERS_ASM=$(shell find . -type f -name "*.inc")
SOURCES_ASM=$(shell find . -type f -name "*.asm")
OBJECTS_ASM=$(patsubst %.asm, $(LIBC32_BUILD_DIR)/asm/%.o, $(SOURCES_ASM))

.PHONY: all clean

all: libc32

libc32: $(LIBC32_BUILD_DIR)/libc32.elf

$(LIBC32_BUILD_DIR)/libc32.elf: $(OBJECTS_ASM) $(OBJECTS_C)
	@mkdir -p $(@D)
	@$(TARGET_LD) $(TARGET_LINKFLAGS) $^ -o $@
	@echo "--> Linked  libc32.elf"

$(LIBC32_BUILD_DIR)/asm/%.o: %.asm $(HEADERS_ASM)
	@mkdir -p $(@D)
	@$(TARGET_ASM) $(TARGET_ASMFLAGS) -o $@ $<
	@echo "--> Assembled: " $<

$(LIBC32_BUILD_DIR)/c/%.o: %.c $(HEADERS_C)
	@mkdir -p $(@D)
	@$(TARGET_CC) $(TARGET_CFLAGS) -c -o $@ $<
	@echo "--> Compiled: " $<

clean:
	@rm -rf $(LIBC32_BUILD_DIR)