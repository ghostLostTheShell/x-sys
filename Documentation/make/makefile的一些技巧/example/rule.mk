

define config_rule
PHONY += $(1)
$(1): 
	@echo 当前规则为 $(1)

endef


list = test1 test2 test3 test4

$(foreach taget, $(list), $(eval $(call config_rule,$(taget))))