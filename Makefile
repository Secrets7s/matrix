-include arch/arm/config.mk
-include portable/config.mk
-include system/config.mk
-include utils/config.mk
-include task/config.mk
-include driver/config.mk
-include itc/config.mk
-include memory/config.mk
-include shell/config.mk

#
# Input arguments:
#	@(BUILD)	- Build path
#	@(TARGET)	- The final object file name
#	@(LDSPATH)	- The path of linker script (META file, link.lds.meta.S)
#	@(CC)		- C compiler (pass by commandline)
#	@(LD)		- C linker (pass by commandline)
#	@(OBJDUMP)	- C object dump
#	@(OBJCOPY)	- C object copy
#	@(CFLAGS)	- C compiler flags
#	@(LFLAGS)	- C linker flags
#	@(SRCDIRS)	- The full path of source files (.c .s .S)
#	@(INCDIRS)	- The full path of header files (.h)
#	@(IGNORES)	- The list of ignore files
#	@(V)		- Silent of not (pass by commandline)
#	@(O)		- Optimization level (pass by commandline)
#

#### makefile's arguments
_V			:= 0
_O			:= -O0 -g
SILENT		 = @
CMSG		 = @echo BUILD: $<
LMSG		 = @echo Generated: $@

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

#### generate target file full path
ROOTPATH	:= $(abspath ./)
SRCDIRS		:= $(subst $(ROOTPATH)/,,$(SRCDIRS))
INCDIRS		:= $(subst $(ROOTPATH)/,,$(INCDIRS))
BUILD		:= $(subst $(ROOTPATH)/,,$(BUILD))
SRCFILES	:= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))
SRCFILES	+= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.cpp))
SRCFILES	+= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.s))
SRCFILES	+= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.S))

# remove ignore files
IGNORES		:= $(patsubst $(ROOTPATH)/%,%,$(IGNORES))
SRCFILES	:= $(filter-out $(IGNORES), $(SRCFILES))

# make objects
OBJS		:= $(patsubst %.c, $(BUILD)/%.o, $(SRCFILES))
OBJS		:= $(patsubst %.cpp, $(BUILD)/%.o, $(OBJS))
OBJS		:= $(patsubst %.s, $(BUILD)/%.o, $(OBJS))
OBJS		:= $(patsubst %.S, $(BUILD)/%.o, $(OBJS))

# make include
I			:= $(foreach dir, $(INCDIRS), -I$(dir))

# linker script name
LDSNAME		:= link.lds
CFLAGS		+= $(_O)
LFLAGS		+= -T$(LDSPATH)/$(LDSNAME)

#### rules
$(BUILD)/$(TARGET).elf : $(OBJS)
	$(SILENT) $(LD) $(LFLAGS) -o $@ $^
	$(LMSG)
	$(SILENT) $(OBJCOPY) -O binary $@ $(BUILD)/$(TARGET).bin
	$(SILENT) $(OBJDUMP) -D $@ > $(BUILD)/$(TARGET).dump

$(BUILD)/%.o : %.c
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(CFLAGS) $(I) -o $@ $<

$(BUILD)/%.o : %.cpp
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(CFLAGS) $(I) -o $@ $<

$(BUILD)/%.o : %.s
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(CFLAGS) $(I) -o $@ $<

$(BUILD)/%.o : %.S
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(CFLAGS) $(I) -o $@ $<
