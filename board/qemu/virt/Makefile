CURPATH				:= $(abspath ./)
# build path
export BUILD		:= $(CURPATH)/build
# exec file name
export TARGET		:= matrix
# compiler
CC					:= aarch64-none-linux-gnu-gcc
LD					:= aarch64-none-linux-gnu-ld
export OBJDUMP		?= aarch64-none-linux-gnu-objdump
export OBJCOPY		?= aarch64-none-linux-gnu-objcopy
# compiler arguments
export CFLAGS		:= -c -nostdlib -Wl,-gc-sections -march=armv8-a+nofp+nosimd
export LFLAGS		:= -T$(CURPATH)/link.lds
# source file path
export SRCDIRS		:=  $(CURPATH)/src	\
						$(CURPATH)/drv	\
						$(CURPATH)/lib
# header file path
export INCDIRS		:=  $(CURPATH)/src	\
						$(CURPATH)/drv	\
						$(CURPATH)/lib

ALL:
	@make -C ../../../ CC=$(CC) LD=$(LD)
clean:
	@rm -rf ./build/*
