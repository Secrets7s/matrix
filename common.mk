SGI_YELL	:= \033[33m
SGI_NONE	:= \033[0m

# print help information
define HELP_MSG
	@echo "$(SGI_YELL)    $(1)$(SGI_NONE)"
endef
