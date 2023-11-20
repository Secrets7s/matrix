CURPATH				:= $(abspath ./)
# build path
export BUILD		:= $(CURPATH)/build
# exec file name
export TARGET		:= matrix
# linker script origin and name
export LDSPATH		:= $(CURPATH)/link.lds.S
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
export INCDIRS		:=  $(CURPATH)/src	\
						$(CURPATH)/drv	\
						$(CURPATH)/lib	\
						$(CURPATH)/test	\
						$(CURPATH)/gicv3

ALL:
	@make -C ../../../ CC=$(CC) LD=$(LD)

clean:
	@rm -rf $(BUILD)/*
	@echo Clean up completed.
