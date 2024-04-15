PROJPATH				:= $(abspath ../../../../)
export BOARD_PATH		:= $(abspath ./)
export KCONFIG_TOOL		:= kconfig-mconf
export PYTHON_TOOL		:= python3
# compiler arguments
export CC				:= armclang

# meta
export META_FILEPATH	:= $(CURPATH)
export META_INCPATH		:= $(CURPATH)

# -------- rules
ALL:
	$(MAKE) -C $(PROJPATH) menuconfig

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
