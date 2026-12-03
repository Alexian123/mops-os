PUGFS_PREFIX = $(PUGFS_DIR)/pugfs-main
export PATH := $(PUGFS_PREFIX)/build:$(PATH)

PUGFS_ZIP = main.zip
PUGFS_ROOT = pugfs/pugfs-main

pugfs: $(PUGFS_ZIP)
	cd pugfs && unzip main.zip
	$(MAKE) -C $(PUGFS_ROOT)

$(PUGFS_ZIP):
	mkdir -p pugfs
	cd pugfs && wget $(PUGFS_URL)

clean-pugfs:
	rm -rf $(PUGFS_ROOT)

clean-pugfs-all:
	rm -rf pugfs/*