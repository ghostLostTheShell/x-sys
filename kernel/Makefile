kernel_cwd=$(project_root)/kernel

kernel-$(CONFIG_TINKER_BOARD_2S_KERNEL)+=tinker_board_2s_kernel
kernel-$(CONFIG_LINUX_KERNEL)+=linux


export INSTALL_MOD_PATH=$(rootfs)

%@kernel: $(bootfs)
	
	@if [ "$(kernel-y)" == "" ]; then echo "未选择编译的内核"; exit 1 ; fi
	@make -C $(kernel_cwd)/$(kernel-y) $(subst @kernel, , $@ ) --no-print-directory


PHONY += help@kernel
help@kernel:

	@echo		'kernel targets:'
	@echo		'	当前编译的uboot为: $(kernel-y)'
	@echo		'	install@kernel	- 安装kernel到指定目录默认为 $(dist_dir) 目录'
	@echo		'	clean@kernel	- 移除所有生成的文件, 但是保留配置文件'
	@echo		'	distclean@kernel	- 移除所有生成的文件'
	@echo		' modules_install@kernel - 安装kernel模块到 $(rootfs)'
