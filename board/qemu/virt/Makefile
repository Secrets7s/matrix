PROJPATH			:= $(abspath ../../../)
export BOARD_PATH	:= $(abspath ./)
export KCONFIG_TOOL	:= kconfig-mconf
export PYTHON_TOOL	:= python3
OUTPUT				:= $(BOARD_PATH)/build
# compiler arguments
OBJDUMP				:= aarch64-none-linux-gnu-objdump
OBJCOPY				:= aarch64-none-linux-gnu-objcopy
export TARGET		:= matrix
export CC			:= aarch64-none-linux-gnu-gcc
export LD			:= aarch64-none-linux-gnu-ld
export CFLAGS		:= -c -nostdlib -Wl,-gc-sections -march=armv8.1-a+nofp+nosimd
export LFLAGS		:= -Map $(OUTPUT)/$(TARGET).map -T$(BOARD_PATH)/link.lds
# source file path
export SRCDIRS		:=  $(BOARD_PATH)/src	\
						$(BOARD_PATH)/drv	\
						$(BOARD_PATH)/lib	\
						$(BOARD_PATH)/test
# header file path
export INCDIRS		:=  $(BOARD_PATH)		\
						$(BOARD_PATH)/src	\
						$(BOARD_PATH)/drv	\
						$(BOARD_PATH)/lib	\
						$(BOARD_PATH)/test
# meta
export META_FILEPATH	:= $(BOARD_PATH)
export META_INCPATH		:= $(BOARD_PATH)

# set default target
.DEFAULT_GOAL 		:= ALL

# -------- kernel process rules
export KAPP_CFLAGS	:= -c
export KAPP_LFLAGS	:= -r -T$(PROJPATH)/kprocess/link.lds -T$(OUTPUT)/$(TARGET).sym
# export os's symbol
define export_sym
	@nm -g $(OUTPUT)/$(TARGET).elf | awk '$$2=="T" && $$3 != "main" && $$3 != "__start" {print $$3 " = 0x" $$1 ";"}' > $(OUTPUT)/$(TARGET).sym
endef

kapp:
	@$(MAKE) -C $(PROJPATH) kapp

kapp-clean:
	@$(MAKE) -C $(PROJPATH) kapp-clean

# -------- kernel rules
ALL:
	$(MAKE) -C $(PROJPATH)
	@$(OBJCOPY) -O binary $(OUTPUT)/$(TARGET).elf $(OUTPUT)/$(TARGET).bin
	@$(OBJDUMP) -D $(OUTPUT)/$(TARGET).elf > $(OUTPUT)/$(TARGET).dump
	$(call export_sym)

# -------- pseudo target
.PHONY: menuconfig clean distclean

menuconfig:
	@$(MAKE) -C $(PROJPATH) menuconfig
clean:
	@$(MAKE) -C $(PROJPATH) clean
distclean:
	@$(MAKE) -C $(PROJPATH) distclean
help:
	@$(MAKE) -C $(PROJPATH) help
