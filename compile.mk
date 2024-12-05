-include common.mk

#
# Input arguments:
#	@(CC)		- C compiler
#	@(AS)		- ASM compiler
#	@(LD)		- Object linker
#	@(OUTPUT)	- The output path for compiler
#	@(CFLAGS)	- C compiler flags
#	@(SFLAGS)	- ASM compiler flags
#	@(LFLAGS)	- Object linker flags
#	@(SRCDIRS)	- The full path of source files (.c .s .S)
#	@(INCDIRS)	- The full path of header files (.h)
#	@(IGNORES)	- The list of ignore files
# Optional input arguments:
#	@(TARGET)	- The final object file name, exclude path
#	@(V)		- Silent of not (pass by commandline)
#	@(O)		- Optimization level (pass by commandline)
# Optional Callback functions:
#	CB_COMPILE(target, depend)	- Called every time after compilation
#	CB_LINK(target, depend)		- Called after linker
#

# -------- parameters checkout
ifeq ($(CC),)
$(error CC should not be null)
endif
ifeq ($(LD),)
$(error LD should not be null)
endif
ifeq ($(AS),)
$(error AS should not be null)
endif
ifeq ($(OUTPUT),)
$(error OUTPUT should not be null)
endif

# -------- makefile's arguments
_V			:= 0
_O			:= -O0 -g
SILENT		 = @
CMSG		 = @echo BUILD: $<
LMSG		 = @echo Generated: $@
TARGET		?= matrix

ifeq ("$(origin V)", "command line")
	_V		:= $(V)
endif

ifeq ($(_V), 1)
	SILENT	 =
	CMSG	 =
endif

ifeq ("$(origin O)", "command line")
	_O		:= -O$(O)
endif

# -------- generate target file full path
ROOTPATH	:= $(abspath ./)
SRCDIRS		:= $(subst $(ROOTPATH)/,,$(SRCDIRS))
INCDIRS		:= $(subst $(ROOTPATH)/,,$(INCDIRS))
OUTPUT		:= $(subst $(ROOTPATH)/,,$(OUTPUT))
SRCFILES	:= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))
SRCFILES	+= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.cpp))
SRCFILES	+= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.s))
SRCFILES	+= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.S))

# remove ignore files
IGNORES		:= $(patsubst $(ROOTPATH)/%,%,$(IGNORES))
SRCFILES	:= $(filter-out $(IGNORES), $(SRCFILES))

# make objects
OBJS		:= $(patsubst %.c, $(OUTPUT)/%.o, $(SRCFILES))
OBJS		:= $(patsubst %.cpp, $(OUTPUT)/%.o, $(OBJS))
OBJS		:= $(patsubst %.s, $(OUTPUT)/%.o, $(OBJS))
OBJS		:= $(patsubst %.S, $(OUTPUT)/%.o, $(OBJS))

# make include
I			:= $(foreach dir, $(INCDIRS), -I$(dir))

# compiler arguments
CFLAGS		+= $(_O)
SFLAGS		+= $(_O)

# -------- rules
$(OUTPUT)/$(TARGET).elf : $(OBJS)
	$(SILENT) $(LD) $(LFLAGS) -o $@ $^
	$(LMSG)
	$(call CB_LINK, $@, $^)

$(OUTPUT)/%.o : %.c
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(CFLAGS) $(I) -o $@ $<
	$(call CB_COMPILE, $@, $<)

$(OUTPUT)/%.o : %.cpp
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(CFLAGS) $(I) -o $@ $<
	$(call CB_COMPILE, $@, $<)

$(OUTPUT)/%.o : %.S
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(AS) $(SFLAGS) $(I) -o $@ $<
	$(call CB_COMPILE, $@, $<)

$(OUTPUT)/%.o : %.s
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(AS) $(SFLAGS) $(I) -o $@ $<
	$(call CB_COMPILE, $@, $<)

# -------- pseudo target
.PHONY: help

help:
	$(call HELP_MSG, " V : Get the detail information of compile if V=1 in commandline.")
	$(call HELP_MSG, " O : The optimization level of compiler.")
	$(call HELP_MSG, "-j : multicore compilation.")
