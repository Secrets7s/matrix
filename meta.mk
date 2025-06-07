# -------- for meta tool

export META_PROJPATH	:= $(abspath ./)
export META_SRCDIRS
export META_INCDIRS

# -------- the meta source files of kernel

META_SRCDIRS			+= $(META_PROJPATH)/arch
META_SRCDIRS			+= $(META_PROJPATH)/driver
META_SRCDIRS			+= $(META_PROJPATH)/filesystem
META_SRCDIRS			+= $(META_PROJPATH)/itc
META_SRCDIRS			+= $(META_PROJPATH)/memory
META_SRCDIRS			+= $(META_PROJPATH)/portable
META_SRCDIRS			+= $(META_PROJPATH)/shell
META_SRCDIRS			+= $(META_PROJPATH)/system
META_SRCDIRS			+= $(META_PROJPATH)/task
META_SRCDIRS			+= $(META_PROJPATH)/utils
META_SRCDIRS			+= $(META_PROJPATH)/kprocess
META_SRCDIRS			+= $(META_PROJPATH)/testbench

# -------- the include path for meta files

META_INCDIRS			+= $(META_PROJPATH)/portable

# -------- meta rules

ALL:
	@$(MAKE) -C $(META_PROJPATH)/tools/meta

clean:
	@$(MAKE) -C $(META_PROJPATH)/tools/meta clean
