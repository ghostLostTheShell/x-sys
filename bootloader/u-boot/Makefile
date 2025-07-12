
CWD=$(shell pwd)
#源码位置
src=$(CWD)/src
U-BOOT_BUILD_DIR=$(CWD)/build
U-BOOT_GIT_URI=https://github.com/u-boot/u-boot.git
config_file=$(src)/.config
ATF_SRC_DIR=$(CWD)/arm-trusted-firmware

# https://github.com/rockchip-linux/rkbin/blob/master/bin/rk33/rk3399_bl31_v1.36.elf
export BL31=$(CWD)/rk3399_bl31_v1.35.elf

ifeq ($(bootfs), "")

	$(error bootfs 未指定)
endif

$(bootfs):
	mkdir $(bootfs)

$(src):

	#git clone $(U-BOOT_GIT_URI) $(src)

fetch-src: $(src) 


$(config_file):
	#tinker_board_2s_defconfig   firefly-rk3399_defconfig
	make -C $(src) tinker_board_2s_defconfig
	#@@@@config_file END

make: fetch-src $(config_file)

	#export CFLAGS='-gdwarf-2' && make -C $(ATF_SRC_DIR) PLAT=rk3399 DEBUG=0 ERROR_DEPRECATED=1 bl31
	make -C $(src) -j$(JOB)

install: make $(bootfs)

	@cp $(src)/idbloader.img $(out_root)/idbloader.img
	@cp $(src)/u-boot.itb $(out_root)/u-boot.itb


clean:

	make -C $(src) distclean
	rm -rf $(out_root)/u-boot.itb
	rm -rf $(out_root)/idbloader.img


menuconfig: $(config_file)

	make -C $(src) menuconfig
	