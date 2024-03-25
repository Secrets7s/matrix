CURPATH				:= $(abspath ./)
CONFIG				:= mxsetup.h
KCONFIG				:= .config
# for kconfig
export PROJPATH		:= $(abspath ../../../../)
# build path
export BUILD		:= $(CURPATH)/build
# exec file name
# export TARGET		:= matrix
# linker script origin and name
# export LDSPATH		:= $(CURPATH)
# compiler
export CC			:= armclang --target=arm-arm-none-eabi -mcpu=cortex-m4
# export LD			:= arm-none-eabi-ld
# export OBJDUMP		?= arm-none-eabi-objdump
# export OBJCOPY		?= arm-none-eabi-objcopy
# compiler arguments
# export CFLAGS		:= --target=arm-arm-none-eabi -mcpu=cortex-m4
# export LFLAGS		:= -Map $(BUILD)/$(TARGET).map
# source file path
# export SRCDIRS		:=  $(CURPATH)/src	\
# 						$(CURPATH)/drv	\
# 						$(CURPATH)/lib	\
# 						$(CURPATH)/test
# header file path
# export INCDIRS		:=  $(CURPATH)		\
# 						$(CURPATH)/src	\
# 						$(CURPATH)/drv	\
# 						$(CURPATH)/lib	\
# 						$(CURPATH)/test

# meta
export META_FILEPATH	:= $(CURPATH)
export META_INCPATH		:= $(CURPATH)

# rules
ALL : $(CONFIG)
	@$(MAKE) -C $(PROJPATH) -f meta.mk

$(CONFIG) : $(KCONFIG)
	@python $(PROJPATH)/tools/kconfig/generate.py $< $@

$(KCONFIG):
	@kconfig-mconf Kconfig

# pseudo target
menuconfig:
	@kconfig-mconf Kconfig
	@python $(PROJPATH)/tools/kconfig/generate.py $(KCONFIG) $(CONFIG)

clean:
	@rm -rf $(BUILD)/*
	@echo clean up completed.

distclean:
	@rm -rf $(BUILD)/* .config .config.old mxsetup.h
	@$(MAKE) -C $(PROJPATH) -f meta.mk clean
	@echo distclean up completed.
