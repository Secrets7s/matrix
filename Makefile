-include common.mk

#
# Input arguments:
#	@(BOARD_PATH)	- Board path
#	@(KCONFIG_TOOL)	- Kconfig tool
#	@(PYTHON_TOOL)	- Python tool
#

# -------- parameters checkout
ifeq ($(BOARD_PATH),)
$(error BOARD_PATH should not be null)
endif
ifeq ($(KCONFIG_TOOL),)
$(error KCONFIG_TOOL should not be null)
endif
ifeq ($(PYTHON_TOOL),)
$(error PYTHON_TOOL should not be null)
endif

# -------- variables
# for compiler.mk
export OUTPUT	?= $(BOARD_PATH)/build
# mxsetup.h and .config
CONFIG			:= $(BOARD_PATH)/mxsetup.h
KCONFIG			:= $(BOARD_PATH)/.config
# for Kconfig tool to modify .config path
export KCONFIG_CONFIG	:= $(KCONFIG)
# default config folder name
DEFCONFIG		?= $(BOARD_PATH)/defconfig

# -------- kernel rules
$(OUTPUT)/$(TARGET).elf : $(CONFIG)
	@$(MAKE) -f meta.mk
	@$(MAKE) -f compile.mk

$(CONFIG) : $(KCONFIG)
	@$(PYTHON_TOOL) ./tools/kconfig/generate.py $< $@

$(KCONFIG):
	@$(KCONFIG_TOOL) Kconfig

%_defconfig:
	@cp $(DEFCONFIG)/$@ $(KCONFIG)

# -------- kernel process rules
kapp:
	@$(MAKE) -f kprocess.mk

kapp-clean:
	@$(MAKE) -f kprocess.mk clean

# -------- pseudo target
.PHONY: menuconfig clean distclean help

menuconfig:
	@$(KCONFIG_TOOL) Kconfig
	@$(PYTHON_TOOL) ./tools/kconfig/generate.py $(KCONFIG) $(CONFIG)
	@$(MAKE) -f meta.mk clean
	@$(MAKE) -f meta.mk
	@rm -rf $(OUTPUT)/*

metaconfig:
	@$(MAKE) -f meta.mk

clean:
	@rm -rf $(OUTPUT)/*
	@echo clean up completed.

distclean:
	@rm -rf $(OUTPUT)/* $(KCONFIG) $(CONFIG)
	@$(MAKE) -f meta.mk clean
	@echo distclean up completed.

help:
	$(call HELP_MSG, " menuconfig : Open mconf UI.")
	$(call HELP_MSG, " metaconfig : Generate META config files.")
	$(call HELP_MSG, " clean : Clean the target exclude config files.")
	$(call HELP_MSG, " distclean : Clean the target include config files.")
	@$(MAKE) -f compile.mk help
