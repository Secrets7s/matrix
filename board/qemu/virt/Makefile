CURPATH				:= $(abspath ./)
CONFIG				:= mxsetup.h
KCONFIG				:= .config
# for kconfig
export PROJPATH		:= $(abspath ../../../)
# build path
export BUILD		:= $(CURPATH)/build
# exec file name
export TARGET		:= matrix
# linker script origin and name
export LDSPATH		:= $(CURPATH)
# compiler
CC					:= aarch64-none-linux-gnu-gcc
LD					:= aarch64-none-linux-gnu-ld
export OBJDUMP		?= aarch64-none-linux-gnu-objdump
export OBJCOPY		?= aarch64-none-linux-gnu-objcopy
# compiler arguments
export CFLAGS		:= -c -nostdlib -Wl,-gc-sections -march=armv8.1-a+nofp+nosimd
export LFLAGS		:= -Map $(BUILD)/$(TARGET).map
# source file path
export SRCDIRS		:=  $(CURPATH)/src	\
						$(CURPATH)/drv	\
						$(CURPATH)/lib	\
						$(CURPATH)/test	\
						$(CURPATH)/gicv3
# header file path
export INCDIRS		:=  $(CURPATH)		\
						$(CURPATH)/src	\
						$(CURPATH)/drv	\
						$(CURPATH)/lib	\
						$(CURPATH)/test	\
						$(CURPATH)/gicv3

# meta
export META_FILEPATH	:= $(CURPATH)
export META_INCPATH		:= $(CURPATH)

# rules
$(BUILD)/$(TARGET).elf : $(CONFIG)
	@$(MAKE) -C $(PROJPATH) -f meta.mk
	@$(MAKE) -C $(PROJPATH) CC=$(CC) LD=$(LD)

$(CONFIG) : $(KCONFIG)
	@python3 $(PROJPATH)/tools/kconfig/generate.py $< $@

$(KCONFIG):
	@kconfig-mconf Kconfig

# pseudo target
menuconfig:
	@kconfig-mconf Kconfig
	@python3 $(PROJPATH)/tools/kconfig/generate.py $(KCONFIG) $(CONFIG)
	@$(MAKE) -C $(PROJPATH) -f meta.mk clean
	@rm -rf $(BUILD)/*

clean:
	@rm -rf $(BUILD)/*
	@echo clean up completed.

distclean:
	@rm -rf $(BUILD)/* .config .config.old mxsetup.h
	@$(MAKE) -C $(PROJPATH) -f meta.mk clean
	@echo distclean up completed.
