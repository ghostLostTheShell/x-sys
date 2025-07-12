
bootloader_pwd=$(project_root)/bootloader

## bootloader-y 为选择编译的 bootloader

bootloader-$(CONFIG_TINKER_BOARD_2_UBOOT)+=tinker_board_uboot
bootloader-$(CONFIG_U-BOOT)+=u-boot

##拉取源码

%@bootloader: $(bootfs)
	@if [ "$(bootloader-y)" == "" ]; then echo "未选择bootloader"; exit 1 ; fi
	make -C $(bootloader_pwd)/$(bootloader-y) $(subst @bootloader, , $@ ) --no-print-directory


PHONY += help@bootloader
help@bootloader:

	@echo		'bootloader targets:'
	@echo		'	当前编译的uboot为: $(bootloader-y)'
	@echo		'	install@bootloader			- 安装bootloader到指定目录默认为 $(dist_dir) 目录'
	@echo		'	clean@bootloader			- 移除所有生成的文件, 但是保留配置文件'
	@echo		'	distclean@bootloader			- 移除所有生成的文件'
	@echo		'	modules_install@bootloader		- 安装kernel模块到 $(rootfs)'