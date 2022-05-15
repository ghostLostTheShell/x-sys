
bootloader_pwd=$(project_root)/bootloader

## bootloader-y 为选择编译的 bootloader

bootloader-$(CONFIG_TINKER_BOARD_2_UBOOT)+=tinker_board_uboot
bootloader-$(CONFIG_U-BOOT)+=u-boot

##拉取源码


#TODO 根据actions 生成目标
action+=clean
action+=make
action+=install
action+=fetch-src

define action_rule

bootloader@$(1):
	make -C $(bootloader_pwd)/$(bootloader-y)

endef


# $(foreach c, $(action), $(eval $(call action_rule,$(c))))


bootloader@fetch-src:
	make -C $(bootloader_pwd)/$(bootloader-y) fetch-src

bootloader@clean:
	@if [ "$(bootloader-y)" == "" ]; then echo "未选择bootloader"; exit 1 ; fi
	make -C $(bootloader_pwd)/$(bootloader-y) clean

# bootloader@dtb:
# 	@if [ "$(bootloader-y)" == "" ]; then echo "未选择bootloader"; exit 1 ; fi
# 	make -C $(bootloader_pwd)/$(bootloader-y) dtb

bootloader@make:
	@if [ "$(bootloader-y)" == "" ]; then echo "未选择bootloader"; exit 1 ; fi
	make -C $(bootloader_pwd)/$(bootloader-y) make

bootloader@menuconfig:
	@if [ "$(bootloader-y)" == "" ]; then echo "未选择bootloader"; exit 1 ; fi
	make -C $(bootloader_pwd)/$(bootloader-y) menuconfig

bootloader@install:
		make -C $(bootloader_pwd)/$(bootloader-y) install
