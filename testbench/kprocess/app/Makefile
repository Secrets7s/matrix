export KAPP_ROOTPATH	:= $(shell pwd)
export KAPP_SRCDIRS		:= $(shell pwd)
export KAPP_INCDIRS		:= $(shell pwd)

all:
	@$(MAKE) -C ../../../board/qemu/virt kapp
	@python3 elf2arr.py build/kapp.elf

clean:
	@$(MAKE) -C ../../../board/qemu/virt kapp-clean
	@rm -rf output.h
