list = 1 2 3 4

#打印内容
$(foreach var, $(list), $(info $(var)))

#生成新的list
new_list = $(foreach var, $(list), $(var).txt)

all:

	@echo $(new_list)