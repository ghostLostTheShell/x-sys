
root=$(shell pwd)
#源码位置
src=$(root)/src
rkbin_src=$(root)/rkbin
config_file=$(src)/.config
TINKER_BOARD_2_UBOOT_GIT_URI=https://gitee.com/qwe123dfe/u-boot.git
TINKER_BOARD_2_UBOOT_GIT_BRANCH=linux4.4-rk3399-debian10
RKBIN_GIT_URI="https://github.com/rockchip-linux/rkbin.git"


$(src):
	git clone $(TINKER_BOARD_2_UBOOT_GIT_URI) $(src)

$(rkbin_src):
	git clone $(RKBIN_GIT_URI) $(rkbin_src)


$(config_file):
	#tinker_board_2s_defconfig   firefly-rk3399_defconfig
	make -C $(src) tinker2_defconfig

fetch-src: $(src) $(rkbin_src)

make-loader: _make
	
	cd $(src) && if [ -f idbloader.img ]; then rm idbloader.img; fi

	cd $(src) && ./tools/mkimage -n rk3399 -T rksd -d ../rkbin/bin/rk33/rk3399_ddr_933MHz_v1.25.bin idbloader.img
	cd $(src) && cat rk3399_loader_v1.25.126.bin >> idbloader.img

_make:  fetch-src $(config_file)

	cd $(src) && ./make.sh


make: make-loader

install: make
	
	cp $(src)/uboot.img $(out_root)
	cp $(src)/rk3399_loader_v1.25.126.bin $(out_root)
	cp $(src)/trust.img $(out_root)


clean:
	make -C $(src) distclean
	# rm -rf $(src)
	# rm -rf $(rkbin_src)

menuconfig: $(config_file)

	make -C $(src) menuconfig

