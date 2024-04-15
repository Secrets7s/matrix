PROJPATH				:= $(abspath ../../../../)
export BOARD_PATH		:= $(abspath ./)
export KCONFIG_TOOL		:= kconfig-mconf
export PYTHON_TOOL		:= python
# compiler arguments
export CC				:= armclang

# meta
export META_FILEPATH	:= $(BOARD_PATH)
export META_INCPATH		:= $(BOARD_PATH)

# -------- rules
ALL:
	$(MAKE) -C $(PROJPATH) menuconfig
	$(MAKE) -C $(PROJPATH) metaconfig

%_defconfig:
	$(MAKE) -C $(PROJPATH) $@

# -------- pseudo target
.PHONY: menuconfig clean distclean

menuconfig:
	$(MAKE) -C $(PROJPATH) menuconfig
distclean:
	$(MAKE) -C $(PROJPATH) distclean
help:
	$(MAKE) -C $(PROJPATH) help
