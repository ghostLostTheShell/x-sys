root=$(shell pwd)
#源码位置
src=$(root)/src

module_install_dir=$(out_root)/rootfs/lib/modules

$(module_install_dir):
	sudo mkdir -p $(module_install_dir)

%:

	make -C $(src) $@

make:

	@make -C $(src) -j12



install: make $(module_install_dir)
	@cp  $(src)/arch/arm64/boot/Image $(bootfs)
	@cp $(src)/arch/arm64/boot/dts/rockchip/tinker_board_2s.dtb $(bootfs)
	@sudo $(root)/install_ko.py -o $(module_install_dir) -s $(src)