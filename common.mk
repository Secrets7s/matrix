# os path include
-include arch/config.mk
-include portable/config.mk
-include system/config.mk
-include utils/config.mk
-include task/config.mk
-include driver/config.mk
-include itc/config.mk
-include memory/config.mk
-include shell/config.mk
-include kprocess/config.mk
-include testbench/config.mk

# standard color definition
SGI_YELL	:= \033[33m
SGI_NONE	:= \033[0m

# print help information
define HELP_MSG
	@echo "$(SGI_YELL)    $(1)$(SGI_NONE)"
endef
