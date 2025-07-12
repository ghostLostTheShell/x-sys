root=$(shell pwd)
#源码位置
src=$(root)/src

config=$(src)/.config

%:
	make -C $(src) $@


savedefconfig:

	make -C $(src) savedefconfig
	cp  $(src)/defconfig $(src)/arch/arm64/configs/morepork_defconfig

$(config): 

	make -C $(src) morepork_defconfig


make: $(config)
	@make -C $(src) -j$(JOB)


modules_install:
	make INSTALL_MOD_PATH=$(INSTALL_MOD_PATH) -C $(src) modules_install 

install: make
	@cp $(src)/arch/arm64/boot/Image $(bootfs)/
	@cp $(src)/arch/arm64/boot/dts/rockchip/rk3399-morepork.dtb $(bootfs)/

clean:
	rm -rf $(bootfs)
	make -C $(src) distclean

fetch-src: 
	
	echo "TODO"
	exit 1
	