# -------- print control

# standard color definition
SGI_GREEN		:= \033[32m
SGI_YELLOW		:= \033[33m
SGI_NONE		:= \033[0m

# print help message
define HELP_MSG
	@echo "$(SGI_GREEN)    $(1)$(SGI_NONE)"
endef

# print warn message
define WARN_MSG
	@echo "$(SGI_YELLOW)    $(1)$(SGI_NONE)"
endef

# print common message
define COMMON_MSG
	@echo "$(SGI_NONE)    $(1)"
endef
