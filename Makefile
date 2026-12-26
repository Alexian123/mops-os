include config/global.mk

.PHONY: all raw run run_debug debug always clean kernel bootloader libc32 programs32

all: raw

include config/toolchain.mk
include config/pugfs.mk

RAW_IMAGE=$(BUILD_DIR)/mops-os.bin

run: raw
	qemu-system-i386 -hda $(RAW_IMAGE)

run_debug: raw
	qemu-system-i386 -hda $(RAW_IMAGE) -S -gdb tcp::1234

debug: raw
	gdb -x $(SCRIPTS_DIR)/debug.gdb

raw: kernel bootloader libc32 programs32
	dd if=$(BUILD_DIR)/bootloader/boot.bin > $(RAW_IMAGE)
	dd if=$(BUILD_DIR)/kernel/kernel.bin >> $(RAW_IMAGE)
	dd if=/dev/zero bs=1048576 count=16 >> $(RAW_IMAGE)
	pugfs_formatter 512 256 2 $(RAW_IMAGE) -f
	pugfs_importer 512 $(RAW_IMAGE) $(PROGRAMS32_BUILD_DIR)/test_prog/test_prog.elf "0:/test.elf"
	pugfs_importer 512 $(RAW_IMAGE) $(PROGRAMS32_BUILD_DIR)/bobinit/bobinit.elf "0:/bobinit.elf"
	pugfs_importer 512 $(RAW_IMAGE) $(PROGRAMS32_BUILD_DIR)/mojosh/mojosh.elf "0:/mojosh.elf"

kernel: always
	$(MAKE) -C $(KERNEL_SRC_DIR)

bootloader: always
	$(MAKE) -C $(BOOTLOADER_SRC_DIR)

libc32: always
	$(MAKE) -C $(LIBC32_SRC_DIR)

programs32: always
	$(MAKE) -C $(PROGRAMS32_SRC_DIR)

always:

clean:
	$(MAKE) -C $(KERNEL_SRC_DIR) clean
	$(MAKE) -C $(BOOTLOADER_SRC_DIR) clean
	$(MAKE) -C $(LIBC32_SRC_DIR) clean
	$(MAKE) -C $(PROGRAMS32_SRC_DIR) clean
	rm -f $(RAW_IMAGE)