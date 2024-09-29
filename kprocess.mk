-include common.mk

#
# APP input arguments:
#	@(KAPP_ROOTPATH)	- The output path of kernel application for compiler
#	@(KAPP_SRCDIRS)		- The full path of source files (.c .s .S)
#	@(KAPP_INCDIRS)		- The full path of header files (.h)
# Board input arguments:
#	@(CC)				- C compiler
#	@(LD)				- C linker
#	@(KAPP_CFLAGS)		- C compiler flags
#	@(KAPP_LFLAGS)		- C linker flags
# Optional input arguments:
#	@(KAPP_TARGET)		- The final object file name, exclude path
#	@(V)				- Silent of not (pass by commandline)
#	@(O)				- Optimization level (pass by commandline)
#

# -------- parameters checkout
ifeq ($(CC),)
$(error CC should not be null)
endif
ifeq ($(LD),)
$(error LD should not be null)
endif
ifeq ($(KAPP_ROOTPATH),)
$(error KAPP_ROOTPATH should not be null)
endif

# -------- makefile's arguments
_V					:= 0
_O					:= -O0 -g
SILENT				 = @
CMSG				 = @echo BUILD: $<
LMSG				 = @echo Generated: $@
KAPP_TARGET			?= kapp
KAPP_OUTPUT			:= $(KAPP_ROOTPATH)/build

ifeq ("$(origin V)", "command line")
	_V				:= $(V)
endif

ifeq ($(_V), 1)
	SILENT	 		 =
	CMSG	 		 =
endif

ifeq ("$(origin O)", "command line")
	_O		:= -O$(O)
endif

# -------- generate target file full path
ROOTPATH			:= $(abspath ./)
KAPP_SRCDIRS		:= $(subst $(KAPP_ROOTPATH)/,,$(KAPP_SRCDIRS))
KAPP_INCDIRS		:= $(subst $(KAPP_ROOTPATH)/,,$(KAPP_INCDIRS))
SRCFILES			:= $(foreach dir, $(KAPP_SRCDIRS), $(wildcard $(dir)/*.c))
SRCFILES			+= $(foreach dir, $(KAPP_SRCDIRS), $(wildcard $(dir)/*.cpp))
SRCFILES			+= $(foreach dir, $(KAPP_SRCDIRS), $(wildcard $(dir)/*.s))
SRCFILES			+= $(foreach dir, $(KAPP_SRCDIRS), $(wildcard $(dir)/*.S))

# make objects
OBJS				:= $(patsubst $(KAPP_ROOTPATH)/%.c, $(KAPP_OUTPUT)/%.o, $(SRCFILES))
OBJS				:= $(patsubst $(KAPP_ROOTPATH)/%.cpp, $(KAPP_OUTPUT)/%.o, $(OBJS))
OBJS				:= $(patsubst $(KAPP_ROOTPATH)/%.s, $(KAPP_OUTPUT)/%.o, $(OBJS))
OBJS				:= $(patsubst $(KAPP_ROOTPATH)/%.S, $(KAPP_OUTPUT)/%.o, $(OBJS))

# make include
I					:= $(foreach dir, $(INCDIRS), -I$(dir))

# compiler arguments
KAPP_CFLAGS			+= $(_O)

# -------- rules
$(KAPP_OUTPUT)/$(KAPP_TARGET).elf : $(OBJS)
	$(SILENT) $(LD) $(KAPP_LFLAGS) -o $@ $^
	$(LMSG)

$(KAPP_OUTPUT)/%.o : $(KAPP_ROOTPATH)/%.c
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(KAPP_CFLAGS) $(I) -o $@ $<

$(KAPP_OUTPUT)/%.o : $(KAPP_ROOTPATH)/%.cpp
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(KAPP_CFLAGS) $(I) -o $@ $<

$(KAPP_OUTPUT)/%.o : $(KAPP_ROOTPATH)/%.s
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(KAPP_CFLAGS) $(I) -o $@ $<

$(KAPP_OUTPUT)/%.o : $(KAPP_ROOTPATH)/%.S
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(KAPP_CFLAGS) $(I) -o $@ $<

# -------- pseudo target
.PHONY: clean

clean:
	@rm -rf $(KAPP_OUTPUT)/*
	@echo clean up completed.
