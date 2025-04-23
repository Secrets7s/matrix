PROJPATH			:= $(abspath ../../../../)
export BOARD_PATH	:= $(abspath ./)
export KCONFIG_TOOL	:= kconfig-mconf
export PYTHON_TOOL	:= python
OUTPUT				:= $(BOARD_PATH)/build
# compiler arguments
FROMELF				:= fromelf
export TARGET		:= matrix
export CC			:= armclang
export AS			:= armclang
export LD			:= armlink
export CFLAGS		:= -xc -std=c99 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c	\
					   -fno-rtti -funsigned-char -fshort-enums -fshort-wchar -gdwarf-4 -ffunction-sections -w	\
					   -DSTM32F407xx -DSTM32F40_41xxx -DUSE_STDPERIPH_DRIVER -MD
export SFLAGS		:= --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -masm=auto  -Wa,armasm,--diag_suppress=A1950W -c	\
					   -gdwarf-4 -Wa,armasm,--pd,"STM32F407xx SETA 1"
export LFLAGS		:= --cpu=Cortex-M4.fp.sp --strict --scatter "$(BOARD_PATH)/link.lds"	\
					   --datacompressor off --summary_stderr --info summarysizes --map --load_addr_map_info --xref --callgraph --symbols	\
					   --info sizes --info totals --info unused --info veneers	\
					   --list "$(OUTPUT)/$(TARGET).map"
# source file path
export SRCDIRS		:=  $(BOARD_PATH)/src	\
						$(BOARD_PATH)/drv	\
						$(BOARD_PATH)/../fwlib/CMSIS/STM32F4xx/Source	\
						$(BOARD_PATH)/../fwlib/STM32F4xx_StdPeriph_Driver/src
# header file path
export INCDIRS		:=  $(BOARD_PATH)		\
						$(BOARD_PATH)/src	\
						$(BOARD_PATH)/drv	\
						$(BOARD_PATH)/../fwlib/CMSIS/Include	\
						$(BOARD_PATH)/../fwlib/STM32F4xx_StdPeriph_Driver/inc	\
						$(BOARD_PATH)/../fwlib/CMSIS/STM32F4xx/Include
# meta
export META_FILEPATH	:= $(BOARD_PATH)
export META_INCPATH		:= $(BOARD_PATH)

# set default target
.DEFAULT_GOAL 		:= ALL

# -------- rules
ALL:
	@$(MAKE) -C $(PROJPATH)
	@$(FROMELF) --i32 $(OUTPUT)/$(TARGET).elf --output $(OUTPUT)/$(TARGET).hex
	@$(FROMELF) -c $(OUTPUT)/$(TARGET).elf > $(OUTPUT)/$(TARGET).dump

%_defconfig:
	@$(MAKE) -C $(PROJPATH) $@

# -------- pseudo target
.PHONY: menuconfig clean distclean help download

menuconfig:
	@$(MAKE) -C $(PROJPATH) menuconfig
clean:
	@$(MAKE) -C $(PROJPATH) clean
distclean:
	@$(MAKE) -C $(PROJPATH) distclean
help:
	@$(MAKE) -C $(PROJPATH) help
# automatically download to RAM or FLASH
download:
	@ST-LINK_CLI.exe -c port=SWD -P $(OUTPUT)/$(TARGET).hex -v -rst
