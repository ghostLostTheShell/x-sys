# 构建发行版
#
#
distribution_root=$(package_root)/distribution

distribution-$(CONFIG_DEBIAN) += debian

ifdef distribution-y

PHONY += build@distribution
build@distribution: $(rootfs)
	@make -C $(distribution_root)/$(distribution-y) build

PHONY += clean@distribution
clean@distribution:
	@make -C $(distribution_root)/$(distribution-y) clean

PHONY += login@distribution
login@distribution:
		@make -C $(distribution_root)/$(distribution-y) login


PHONY += help@distribution
help@distribution:
	@echo		'distribution targets:'
	@echo		'	当前编译的uboot为: $(distribution-y)'
	@echo		'	build@distribution	- 构建并安装$(distribution-y)到指定目录，默认为 $(rootfs) 目录'
#TODO clean@distribution
	@echo		'	clean@distribution	- 移除所有生成的文件, 但是保留配置文件'
#TODO	distclean@distribution
	@echo		'	distclean@distribution	- 移除所有生成的文件'
	@echo		''
	
endif