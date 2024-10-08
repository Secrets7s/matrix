export META_PROJPATH	:= $(abspath $(dir $(MAKEFILE_LIST)))
export META_BUILD 		:= $(META_PROJPATH)
export META_FILEPATH
export META_INCPATH

#### Meta coding files path
META_FILEPATH			+= $(META_PROJPATH)/arch
META_FILEPATH			+= $(META_PROJPATH)/driver
META_FILEPATH			+= $(META_PROJPATH)/filesystem
META_FILEPATH			+= $(META_PROJPATH)/itc
META_FILEPATH			+= $(META_PROJPATH)/memory
META_FILEPATH			+= $(META_PROJPATH)/portable
META_FILEPATH			+= $(META_PROJPATH)/shell
META_FILEPATH			+= $(META_PROJPATH)/system
META_FILEPATH			+= $(META_PROJPATH)/task
META_FILEPATH			+= $(META_PROJPATH)/utils
META_FILEPATH			+= $(META_PROJPATH)/kprocess
META_FILEPATH			+= $(META_PROJPATH)/testbench

#### Meta include header files path
META_INCPATH			+= $(META_PROJPATH)/portable

#### rules
ALL:
	@$(MAKE) -C $(META_PROJPATH)/tools/meta

clean:
	@$(MAKE) -C $(META_PROJPATH)/tools/meta clean
