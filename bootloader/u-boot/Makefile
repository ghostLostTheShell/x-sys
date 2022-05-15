
CWD=$(shell pwd)
#源码位置
src=$(CWD)/src
U-BOOT_BUILD_DIR=$(CWD)/build
U-BOOT_GIT_URI=https://github.com/u-boot/u-boot.git
config_file=$(src)/.config
ATF_SRC_DIR=$(CWD)/arm-trusted-firmware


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

make: fetch-src $(config_file)

	#export CFLAGS='-gdwarf-2' && make -C $(ATF_SRC_DIR) PLAT=rk3399 DEBUG=0 ERROR_DEPRECATED=1 bl31
	make -C $(src) -j12

install: make $(bootfs)
	$(CWD)/loaderimage --pack --uboot $(src)/u-boot.bin uboot.img 0x00200000

	cp $(src)/idbloader.img $(out_root)/idbloader.img
	cp boot.cfg $(bootfs)/boot.cfg
	mv uboot.img $(out_root)/uboot.img


clean:

	make -C $(src) distclean
	rm -rf $(bootfs)

menuconfig: $(config_file)

	make -C $(src) menuconfig