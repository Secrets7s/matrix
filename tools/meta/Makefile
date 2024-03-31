#
# Meta coding by Macro.
# Called by TOP level Makefil.
#

ifeq ($(V), 1)
	SILENT	 =
	MSG		 =
else
	SILENT	 = @
	MSG		 = @echo META: $(subst $(META_PROJPATH)/,,$<)
endif

CC			?= gcc
META_SUFFIX	:= meta.S

#
# Input arguments:
# 	$(META_PROJPATH)	- The full path of project
# 	$(META_FILEPATH)	- The full path of meta file (must be a subset of $(META_PROJPATH))
# 	$(META_INCPATH)		- The full path of configuration C Header
# 	$(META_BUILD)		- The full path of the BUILD (must be a subset of $(META_PROJPATH))
#	$(CC)				- C compiler, pass by commandline (default: gcc)
#	$(META_SUFFIX)		- The suffix of meta files (default: meta.S)
#

#### prepare

METAFILES	:= $(foreach dir, $(META_FILEPATH), $(wildcard $(dir)/*.$(META_SUFFIX)))
EXPORTFILES	:= $(patsubst %.$(META_SUFFIX),%,$(METAFILES))
I			:= $(foreach dir, $(META_INCPATH), -I$(dir))

#### compiler supports

ifeq ($(findstring gcc, $(CC)), gcc)
METAFLAG	:= -E -P
else ifeq ($(CC), armclang)
METAFLAG	:= --target=arm-arm-none-eabi -mcpu=cortex-m4 -E -P
else
$(error META Tool: Compiler not support.)
endif

#### rules

ALL : $(EXPORTFILES)

$(META_BUILD)/% : $(META_PROJPATH)/%.$(META_SUFFIX)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(CC) $(METAFLAG) $(I) -o $@ $<
	$(MSG)

clean:
	$(SILENT) rm -rf $(EXPORTFILES)
